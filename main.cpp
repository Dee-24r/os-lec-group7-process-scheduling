#include "scheduler.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

Process* readProcesses(const char* fileName, int& count);
void copyProcesses(const Process originalProcesses[], Process processes[], int count);
void displayResults(ostream& output, const string& heading, const Process processes[], int count, const SimulationResult& result);
  
int main() {
    int count = 0;
    Process* originalProcesses = readProcesses("processes.txt", count);

    if (originalProcesses == nullptr) {
        cerr << "Could not read processes.txt.\n";
        return 1;
    }

    // Open the file once so all runs go into the same report.
    ofstream resultsFile("results.txt");
    if (!resultsFile) {
        cerr << "Could not open results.txt.\n";
        delete[] originalProcesses;
        return 1;
    }

    Process* processes = new Process[count];

    // Restore the original process data before each scheduling run.
    copyProcesses(originalProcesses, processes, count);
    SimulationResult result = fcfs(processes, count);
    string heading = "First Come First Served (FCFS)";
    displayResults(cout, heading, processes, count, result);
    displayResults(resultsFile, heading, processes, count, result);

    copyProcesses(originalProcesses, processes, count);
    result = sjf(processes, count);
    heading = "Shortest Job First (SJF) (non-preemptive)";
    displayResults(cout, heading, processes, count, result);
    displayResults(resultsFile, heading, processes, count, result);

    copyProcesses(originalProcesses, processes, count);
    result = srtn(processes, count);
    heading = "Shortest Remaining Time Next (SRTN) (preemptive)";
    displayResults(cout, heading, processes, count, result);
    displayResults(resultsFile, heading, processes, count, result);

    // Run and report each Round Robin quantum separately.
    const int quanta[] = {10, 50, 100};

    for (int quantum : quanta) {
        copyProcesses(originalProcesses, processes, count);
        result = roundRobin(processes, count, quantum);
        heading = "Round Robin (RR) — Quantum = " + to_string(quantum);
        displayResults(cout, heading, processes, count, result);
        displayResults(resultsFile, heading, processes, count, result);
    }

    delete[] processes;
    delete[] originalProcesses;

    return 0;
}


// Read the process count and records from the input file.
// Return the allocated array on success or nullptr if reading fails.
// The caller is responsible for freeing the array with delete[].
Process* readProcesses(const char* fileName, int& count) {
    ifstream inputFile(fileName);

    // The first value in the file is the number of processes.
    if (!(inputFile >> count) || count < 0) {
        count = 0;
        return nullptr;
    }

    Process* processes = new Process[count];

    for (int i = 0; i < count; i++) {
        // Each record contains the process ID, arrival time, and CPU time.
        if (!(inputFile >> processes[i].id
                        >> processes[i].arrivalTime
                        >> processes[i].cpuTime)) {
            // Discard the partial array if a record cannot be read.
            delete[] processes;
            count = 0;
            return nullptr;
        }

        // The process starts with all its CPU time left.
        // The scheduler records its completion time when it finishes.
        processes[i].remainingTime = processes[i].cpuTime;
        processes[i].completionTime = 0;
    }

    return processes;
}

// Restore the original process data before each scheduling run.
// This gives every algorithm and Round Robin quantum the same starting state.
void copyProcesses(const Process originalProcesses[], Process processes[], int count) {
    for (int i = 0; i < count; i++) {
        processes[i] = originalProcesses[i];
    }
}


// Print one scheduling run to the destination supplied by the caller.
// Pass cout for terminal output or an open ofstream for file output.
void displayResults(ostream& output, const string& heading, const Process processes[], int count, const SimulationResult& result) {
    double totalWaitingTime = 0;
    double totalExecutionTime = 0;

    for (int i = 0; i < count; i++) {
        // Turnaround spans arrival to completion. Subtract CPU service
        // time to get the time the process spent waiting.
        int turnaroundTime = processes[i].completionTime - processes[i].arrivalTime;
        totalWaitingTime += turnaroundTime - processes[i].cpuTime;
        totalExecutionTime += processes[i].cpuTime;
    }

    // Leave the average at zero when there are no processes.
    double averageWaitingTime = 0;
    if (count > 0) {
        averageWaitingTime = totalWaitingTime / count;
    }

    // CPU efficiency is the percentage of execution and switching time
    // spent running processes. Idle time is excluded from this calculation.
    double cpuEfficiency = 0;
    double totalCpuTime = totalExecutionTime + result.totalSwitchingTime;
    if (totalCpuTime > 0) {
        cpuEfficiency = 100.0 * totalExecutionTime / totalCpuTime;
    }

    // Print the totals for this run, followed by each process's results.
    output << heading << ":\n";
    output << "Total Time: " << result.totalTime << " time units\n";
    output << fixed << setprecision(2);
    output << "Average Waiting Time: " << averageWaitingTime << " time units\n";
    output << "CPU Efficiency: " << cpuEfficiency << "%\n";

    for (int i = 0; i < count; i++) {
        int turnaroundTime = processes[i].completionTime - processes[i].arrivalTime;

        output << "Process " << processes[i].id << ":\n";
        output << "  Service time = " << processes[i].cpuTime << '\n';
        output << "  Turnaround time = " << turnaroundTime << '\n';
    }

    output << '\n';
}