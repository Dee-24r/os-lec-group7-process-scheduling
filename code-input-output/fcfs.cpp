#include "scheduler.h"

SimulationResult fcfs(Process processes[], int count) {
    int currentTime = 0;
    int totalSwitchingTime = 0;

    // The input is sorted by arrival time, so FCFS runs jobs in input order.
    for (int i = 0; i < count; i++) {
        // If the next job hasn't arrived, advance the clock to its arrival.
        if (processes[i].arrivalTime > currentTime) {
            currentTime = processes[i].arrivalTime;
        }

        // Charge half a switch for the first process and a full switch thereafter.
        const int switchTime = i > 0 ? SWITCH_TIME : SWITCH_TIME / 2;
        currentTime += switchTime;
        totalSwitchingTime += switchTime;

        // Run the full CPU burst without interruption.
        currentTime += processes[i].cpuTime;

        // Record when the job finishes and mark its remaining work as zero.
        processes[i].completionTime = currentTime;
        processes[i].remainingTime = 0;
    }

    // Charge half a switch after the last process finishes.
    if (count > 0) {
        currentTime += SWITCH_TIME / 2;
        totalSwitchingTime += SWITCH_TIME / 2;
    }
    return {currentTime, totalSwitchingTime};
}