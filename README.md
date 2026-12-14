# CPU Scheduling Simulator

CSC 332 · Group 7

A C++ program that runs four CPU scheduling algorithms on the same workload:

- First-Come, First-Served (FCFS)
- Shortest Job First (SJF), non-preemptive
- (Shortest Remaining Time Next (SRTN), preemptive)
- Round Robin (RR), with time quanta of 10, 50, and 100

## Team

| Member | Role | Algorithms |
|---|---|---|
| Oluwafunmilayo Oshebeyo | Manager | FCFS, SRTN |
| Jackson Shi | Data Analyst | SJF |
| Mohammad Faaiq | Requirements and QA Analyst | Round Robin |


## Input and output

Keep `processes.txt` in the repository folder. The first line is the number of processes. Each remaining line contains a process ID, arrival time, and CPU burst time, in that order. List the processes in arrival order.

The program prints results to the terminal and writes them to `results.txt`. Each run reports total time, average waiting time, average turnaround time, CPU efficiency, and the number of context switches.

## Build and run

From the repository folder, run these commands in PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp fcfs.cpp sjf.cpp srtn.cpp round_robin.cpp -o scheduler.exe
.\scheduler.exe
```