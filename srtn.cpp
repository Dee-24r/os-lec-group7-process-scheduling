#include "scheduler.h"

// Find the ready process with the least CPU time remaining.
// Prefer the given process on a tie. Return count if no process is ready.
int findShortestReady(const Process processes[], int count, int currentTime, int preferredProcess) {
    int shortest = count;

    if (preferredProcess < count &&
        processes[preferredProcess].remainingTime > 0) {
        shortest = preferredProcess;
    }

    // Arrivals are sorted, so later entries are still in the future.
    for (int i = 0; i < count && processes[i].arrivalTime <= currentTime; i++) {
        if (processes[i].remainingTime > 0 &&
            (shortest == count || processes[i].remainingTime < processes[shortest].remainingTime)) {
            shortest = i;
        }
    }

    return shortest;
}

SimulationResult srtn(Process processes[], int count) {
    const int NO_PROCESS = count;
    int currentTime = 0;
    int totalSwitchingTime = 0;
    int completed = 0;
    int nextArrival = 0;
    int previousProcess = NO_PROCESS;

    while (completed < count) {
        int selected = findShortestReady(processes, count, currentTime, previousProcess);

        // When the CPU is idle, advance directly to the next arrival.
        if (selected == NO_PROCESS) {
            currentTime = processes[nextArrival].arrivalTime;
            continue;
        }

        // The first dispatch is free. Later changes of process cost SWITCH_TIME.
        if (previousProcess != NO_PROCESS && selected != previousProcess) {
            currentTime += SWITCH_TIME;
            totalSwitchingTime += SWITCH_TIME;

            // A process that arrives during the switch may now be the shortest.
            selected = findShortestReady(processes, count, currentTime, selected);
        }

        // Move the arrival index to the first process still in the future.
        while (nextArrival < count && processes[nextArrival].arrivalTime <= currentTime) {
            nextArrival++;
        }

        int runTime = processes[selected].remainingTime;

        // Run only until completion or the next arrival, whichever comes first.
        if (nextArrival < count) {
            int timeUntilArrival = processes[nextArrival].arrivalTime - currentTime;

            if (timeUntilArrival < runTime) {
                runTime = timeUntilArrival;
            }
        }

        currentTime += runTime;
        processes[selected].remainingTime -= runTime;

        if (processes[selected].remainingTime == 0) {
            processes[selected].completionTime = currentTime;
            completed++;
        }

        previousProcess = selected;
    }

    return {currentTime, totalSwitchingTime};
}