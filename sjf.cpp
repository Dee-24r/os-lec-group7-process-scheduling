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

        if (completedCount > 0) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;
        }

        currentTime += processes[shortestIndex].cpuTime;
        processes[shortestIndex].remainingTime = 0;
        processes[shortestIndex].completionTime = currentTime;
        completed[shortestIndex] = true;
        completedCount++;
    }

    return {currentTime, totalSwitchingTime};
}
