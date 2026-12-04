#include "scheduler.h"

SimulationResult fcfs(Process processes[], int count) {
    int currentTime = 0;
    int totalSwitchingTime = 0;

    for (int i = 0; i < count; i++) {
        if (processes[i].arrivalTime > currentTime) {
            currentTime = processes[i].arrivalTime;
        }
        
        if (i > 0) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;
        }

        currentTime += processes[i].cpuTime;
        processes[i].completionTime = currentTime;
    }

    return {currentTime, totalSwitchingTime};
}