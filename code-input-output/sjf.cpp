#include "scheduler.h"
#include <climits>

SimulationResult sjf(Process processes[], int count) {
    int currentTime = 0;
    int totalSwitchingTime = 0;
    int completedCount = 0;
    bool completed[100] = {false};

    while (completedCount < count) {
        int shortestIndex = -1;
        int minCpuTime = INT_MAX;

        for (int i = 0; i < count; i++) {
            if (!completed[i] && processes[i].arrivalTime <= currentTime) {
                if (processes[i].cpuTime < minCpuTime) {
                    minCpuTime = processes[i].cpuTime;
                    shortestIndex = i;
                }
            }
        }

        if (shortestIndex == -1) {
            int nextArrival = INT_MAX;
            for (int i = 0; i < count; i++) {
                if (!completed[i] && processes[i].arrivalTime < nextArrival) {
                    nextArrival = processes[i].arrivalTime;
                }
            }
            currentTime = nextArrival;
            continue;
        }

        // Charge half a switch for the first process and a full switch thereafter.
        const int switchTime = completedCount > 0 ? SWITCH_TIME : SWITCH_TIME / 2;
        currentTime += switchTime;
        totalSwitchingTime += switchTime;

        currentTime += processes[shortestIndex].cpuTime;
        processes[shortestIndex].remainingTime = 0;
        processes[shortestIndex].completionTime = currentTime;
        completed[shortestIndex] = true;
        completedCount++;
    }

    // Charge half a switch after the last process finishes.
    if (count > 0) {
        currentTime += SWITCH_TIME / 2;
        totalSwitchingTime += SWITCH_TIME / 2;
    }
    return {currentTime, totalSwitchingTime};
}
