#include "scheduler.h"

// Run each process to completion in arrival order.
// Processes with the same arrival time run in input order.
SimulationResult fcfs(Process processes[], int count) {
    int currentTime = 0;
    int totalSwitchingTime = 0;

    for (int i = 0; i < count; i++) {
        // If the next process has yet to arrive, advance past the idle time.
        if (processes[i].arrivalTime > currentTime) {
            currentTime = processes[i].arrivalTime;
        }

        // Charge the switch before each dispatch after the first.
        // This also applies when the CPU was idle between processes.
        if (i > 0) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;
        }

        // FCFS is non-preemptive, so the process uses its full CPU time.
        currentTime += processes[i].cpuTime;
        processes[i].completionTime = currentTime;
    }

    return {currentTime, totalSwitchingTime};
}