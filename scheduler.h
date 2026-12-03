#pragma once

const int SWITCH_TIME = 2;

struct Process {
    int id;
    int arrivalTime;
    int cpuTime;
    int remainingTime;
    int completionTime;
};

struct SimulationResult {
    int totalTime;
    int totalSwitchingTime;
};

SimulationResult fcfs(Process processes[], int count);
SimulationResult sjf(Process processes[], int count);
SimulationResult srtn(Process processes[], int count);
SimulationResult roundRobin(Process processes[], int count, int quantum);