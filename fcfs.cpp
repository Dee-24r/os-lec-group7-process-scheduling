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

        // Charge a context switch before every job after the first.
        if (i > 0) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;
        }

        // Run the full CPU burst without interruption.
        currentTime += processes[i].cpuTime;

        // Record when the job finishes and mark its remaining work as zero.
        processes[i].completionTime = currentTime;
        processes[i].remainingTime = 0;
    }

    return {currentTime, totalSwitchingTime};
}