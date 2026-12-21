#include <cassert>
#include <iostream>
#include <vector>
#include "scheduler.h"

int main() {
    std::vector<Process> processes = {
        {1, 0, 5, 0, 0, 0, 0, 0},
        {2, 1, 3, 0, 0, 0, 0, 0},
        {3, 2, 1, 0, 0, 0, 0, 0},
        {4, 3, 2, 0, 0, 0, 0, 0}
    };

    roundRobin(processes, 2);

    assert(processes[0].completionTime == 12);
    assert(processes[0].turnaroundTime == 12);
    assert(processes[0].waitingTime == 7);
    assert(processes[0].responseTime == 0);

    assert(processes[1].completionTime == 11);
    assert(processes[1].turnaroundTime == 10);
    assert(processes[1].waitingTime == 7);
    assert(processes[1].responseTime == 1);

    assert(processes[2].completionTime == 5);
    assert(processes[2].turnaroundTime == 3);
    assert(processes[2].waitingTime == 2);
    assert(processes[2].responseTime == 2);

    assert(processes[3].completionTime == 9);
    assert(processes[3].turnaroundTime == 6);
    assert(processes[3].waitingTime == 4);
    assert(processes[3].responseTime == 4);

    std::cout << "Round Robin unit tests passed successfully!\n";
    return 0;
}
