#include "scheduling.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <cassert>
int main(int argc, char* argv[]) {
    Process one[] = {{1,0,25,0,0}};
    auto a = roundRobin(one,1,10);
    assert(a.totalTime == 25 && a.totalSwitchingTime == 0);
    Process two[] = {{1,0,15,0,0},{2,0,5,0,0}};
    auto b = roundRobin(two,2,10);
    assert(b.totalTime == 24 && b.totalSwitchingTime == 4 && two[1].completionTime == 17);
    Process idle[] = {{1,3,2,0,0},{2,10,1,0,0}};
    auto c = roundRobin(idle,2,10);
    assert(c.totalTime == 11 && c.totalSwitchingTime == 0);
    std::ifstream in(argc > 1 ? argv[1] : "input.txt");
    int count;
    if (!(in >> count) || count <= 0) return 1;
    std::vector<Process> original(count);
    for (auto& p : original) if (!(in >> p.id >> p.arrivalTime >> p.cpuTime)) return 1;
    for (int quantum : {10,50,100}) {
        auto processes = original;
        auto result = roundRobin(processes.data(),count,quantum);
        int execution = 0; long long waiting = 0;
        for (const auto& p : processes) {
            execution += p.cpuTime;
            waiting += p.completionTime-p.arrivalTime-p.cpuTime;
            assert(p.remainingTime == 0 && p.completionTime >= p.arrivalTime+p.cpuTime);
        }
        std::cout << std::fixed << std::setprecision(2)
          << "Round Robin (RR) -- Quantum = " << quantum << ":\n"
          << "Total Time: " << result.totalTime << " time units\n"
          << "Average Waiting Time: " << double(waiting)/count << " time units\n"
          << "CPU Efficiency: " << 100.0*execution/(execution+result.totalSwitchingTime) << "%\n"
          << "Execution Time: " << execution << "\nContext Switches: " << result.totalSwitchingTime/SWITCH_TIME
          << "\nTotal Switching Time: " << result.totalSwitchingTime << '\n';
        for (const auto& p : processes) std::cout << "Process " << p.id << ":\n  Service time = " << p.cpuTime << "\n  Turnaround time = " << p.completionTime-p.arrivalTime << '\n';
        std::cout << '\n';
    }
}
