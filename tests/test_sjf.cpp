#include <cassert>
#include <iostream>
#include <vector>
#include "process.h"
#include "scheduler.h"


int main() {
    std::vector<Process> processes = {
        {1, 0, 7, 1, 0, 0, 0, 0},
        {2, 2, 4, 2, 0, 0, 0, 0},
        {3, 4, 1, 3, 0, 0, 0, 0},
        {4, 5, 4, 4, 0, 0, 0, 0}
    };


    sjf(processes);


    std::cout << "\n===== SJF (NON-PREEMPTIVE) TEST RESULTS =====\n";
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


    assert(processes[0].pid == 1);
    assert(processes[0].completionTime == 7);
    assert(processes[0].waitingTime == 0);
    assert(processes[0].responseTime == 0);


    assert(processes[1].pid == 3);
    assert(processes[1].completionTime == 8);
    assert(processes[1].waitingTime == 3);
    assert(processes[1].responseTime == 3);


    assert(processes[2].pid == 2);
    assert(processes[2].completionTime == 12);
    assert(processes[2].waitingTime == 6);
    assert(processes[2].responseTime == 6);


    assert(processes[3].pid == 4);
    assert(processes[3].completionTime == 16);
    assert(processes[3].waitingTime == 7);
    assert(processes[3].responseTime == 7);


    std::cout << "\nAll SJF tests passed!\n";
    return 0;
}
