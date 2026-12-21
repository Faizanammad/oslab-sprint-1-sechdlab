#include <cassert>
#include <iostream>
#include <vector>
#include "scheduler.h"

int main() {
    std::vector<Process> processes = {
        {1, 0, 4, 2, 0, 0, 0, 0},
        {2, 1, 3, 1, 0, 0, 0, 0},
        {3, 2, 1, 3, 0, 0, 0, 0},
        {4, 3, 2, 2, 0, 0, 0, 0}
    };

    priorityScheduling(processes);

    assert(processes[0].completionTime == 4);
    assert(processes[0].waitingTime == 0);

    assert(processes[1].completionTime == 7);
    assert(processes[1].waitingTime == 3);

    assert(processes[2].completionTime == 10);
    assert(processes[2].waitingTime == 7);

    assert(processes[3].completionTime == 9);
    assert(processes[3].waitingTime == 4);

    std::cout << "Priority Scheduling unit tests passed successfully!\n";
    return 0;
}
