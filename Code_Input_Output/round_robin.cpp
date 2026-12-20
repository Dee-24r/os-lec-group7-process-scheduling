#include "scheduler.h"
#include <algorithm>
#include <queue>
#include <stdexcept>

SimulationResult roundRobin(Process processes[], int count, int quantum) {
    // Validate the process count and quantum before scheduling.
    if (count < 0 || quantum <= 0) throw std::invalid_argument("Invalid count or quantum");
    // Store indices of ready processes in FIFO order.
    std::queue<int> ready;
    // Track elapsed simulation time and context-switch overhead.
    int currentTime = 0, totalSwitchingTime = 0;
    // Track the next arrival, completed jobs, and previously running process.
    int next = 0, completed = 0, previous = -1;
    // Validate input and reset each process for a fresh simulation.
    for (int i = 0; i < count; ++i) {
        if (processes[i].cpuTime <= 0 || processes[i].arrivalTime < 0 ||
            (i > 0 && processes[i].arrivalTime < processes[i-1].arrivalTime))
            throw std::invalid_argument("Expected positive CPU times and sorted arrivals");
        processes[i].remainingTime = processes[i].cpuTime;
        processes[i].completionTime = 0;
    }
    
    // Add every process that has arrived by the current time to the ready queue.
    auto admit = [&]() {
        while (next < count && processes[next].arrivalTime <= currentTime)
            ready.push(next++);
    };

    bool firstDispatch = true;
    // Continue until every process has completed.
    while (completed < count) {
        admit();
        // If the CPU is idle, jump to the next arrival and clear the previous process.
        if (ready.empty()) {
            currentTime = processes[next].arrivalTime;
            previous = -1;
            admit();
        }
        // Select the oldest ready process.
        int running = ready.front();
        ready.pop();
        // Charge half a switch at the first dispatch.
        if (firstDispatch) {
            currentTime += SWITCH_TIME / 2;
            totalSwitchingTime += SWITCH_TIME / 2;
            firstDispatch = false;
            admit();
        } else if (previous != -1 && previous != running) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;
            admit();
        }
        // Run for the smaller of the quantum and the remaining CPU time.
        int duration = std::min(quantum, processes[running].remainingTime);
        int endTime = currentTime + duration;
        // Process arrival events before the next completion or timer event.
        while (next < count && processes[next].arrivalTime < endTime) {
            currentTime = processes[next].arrivalTime;
            admit();
        }
        // Advance to the end of the slice and deduct the CPU time used.
        currentTime = endTime;
        processes[running].remainingTime -= duration;
        // Admit boundary arrivals before requeuing the running process.
        admit();
        // Record completion if finished; otherwise return the process to the queue.
        if (processes[running].remainingTime == 0) {
            processes[running].completionTime = currentTime;
            ++completed;
        } else {
            ready.push(running);
        }
        // Remember the running process for the next dispatch.
        previous = running;
    }
    // Return elapsed time and switching time to the shared reporting function.
    // Charge half a switch after the last process finishes.
    if (count > 0) {
        currentTime += SWITCH_TIME / 2;
        totalSwitchingTime += SWITCH_TIME / 2;
    }
    return {currentTime, totalSwitchingTime};
}