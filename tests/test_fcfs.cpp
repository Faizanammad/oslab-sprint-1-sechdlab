#include <cassert>
#include <iostream>
#include <vector>
#include "process.h"
#include "scheduler.h"


int main() {
    std::vector<Process> processes = {
        {1, 0, 5, 1, 0, 0, 0, 0},
        {2, 2, 3, 2, 0, 0, 0, 0},
        {3, 4, 2, 3, 0, 0, 0, 0}
    };


    fcfs(processes);


    std::cout << "\n===== FCFS TEST RESULTS =====\n";
    std::cout << "PID\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n";


    for (const Process& p : processes) {
        std::cout << p.pid << "\t"
                  << p.arrivalTime << "\t"
                  << p.burstTime << "\t"
                  << p.priority << "\t"
                  << p.completionTime << "\t"
                  << p.turnaroundTime << "\t"
                  << p.waitingTime << "\t"
                  << p.responseTime << "\n";
    }


    assert(processes[0].completionTime == 5);
    assert(processes[1].completionTime == 8);
    assert(processes[2].completionTime == 10);


    assert(processes[0].waitingTime == 0);
    assert(processes[1].waitingTime == 3);
    assert(processes[2].waitingTime == 4);


    assert(processes[0].responseTime == 0);
    assert(processes[1].responseTime == 3);
    assert(processes[2].responseTime == 4);


    std::cout << "\nAll FCFS tests passed!\n";
    return 0;
}
