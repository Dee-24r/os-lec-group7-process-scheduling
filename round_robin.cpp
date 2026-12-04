#include "scheduling.h"
#include <algorithm>
#include <queue>
#include <stdexcept>

SimulationResult roundRobin(Process processes[], int count, int quantum) {
    if (count < 0 || quantum <= 0) throw std::invalid_argument("Invalid count or quantum");
    std::queue<int> ready;
    int currentTime = 0, totalSwitchingTime = 0;
    int next = 0, completed = 0, previous = -1;
    for (int i = 0; i < count; ++i) {
        if (processes[i].cpuTime <= 0 || processes[i].arrivalTime < 0 ||
            (i > 0 && processes[i].arrivalTime < processes[i-1].arrivalTime))
            throw std::invalid_argument("Expected positive CPU times and sorted arrivals");
        processes[i].remainingTime = processes[i].cpuTime;
        processes[i].completionTime = 0;
    }
    auto admit = [&]() {
        while (next < count && processes[next].arrivalTime <= currentTime)
            ready.push(next++);
    };
    while (completed < count) {
        admit();
        if (ready.empty()) {
            currentTime = processes[next].arrivalTime;
            previous = -1;
            admit();
        }
        int running = ready.front();
        ready.pop();
        if (previous != -1 && previous != running) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;
            admit();
        }
        int duration = std::min(quantum, processes[running].remainingTime);
        int endTime = currentTime + duration;
        // Process arrival events before the next completion or timer event.
        while (next < count && processes[next].arrivalTime < endTime) {
            currentTime = processes[next].arrivalTime;
            admit();
        }
        currentTime = endTime;
        processes[running].remainingTime -= duration;
        admit();
        if (processes[running].remainingTime == 0) {
            processes[running].completionTime = currentTime;
            ++completed;
        } else {
            ready.push(running);
        }
        previous = running;
    }
    return {currentTime, totalSwitchingTime};
}
