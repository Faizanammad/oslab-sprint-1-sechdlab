#include <cassert>
#include <iostream>
#include <vector>
#include "scheduler.h"

int main() {
    // P1: AT=0, BT=4, Prio=2 -> runs 0-1 (rem 3), 4-7 -> CT=7, TAT=7, WT=3, RT=0
    // P2: AT=1, BT=3, Prio=1 -> runs 1-4 -> CT=4, TAT=3, WT=0, RT=0
    // P3: AT=2, BT=1, Prio=3 -> runs 9-10 -> CT=10, TAT=8, WT=7, RT=7
    // P4: AT=3, BT=2, Prio=2 -> runs 7-9 -> CT=9, TAT=6, WT=4, RT=4
    std::vector<Process> processes = {
        {1, 0, 4, 2, 0, 0, 0, 0},
        {2, 1, 3, 1, 0, 0, 0, 0},
        {3, 2, 1, 3, 0, 0, 0, 0},
        {4, 3, 2, 2, 0, 0, 0, 0}
    };

    preemptivePriority(processes);

    assert(processes[0].completionTime == 7);
    assert(processes[0].waitingTime == 3);

    assert(processes[1].completionTime == 4);
    assert(processes[1].waitingTime == 0);

    assert(processes[2].completionTime == 10);
    assert(processes[2].waitingTime == 7);

    assert(processes[3].completionTime == 9);
    assert(processes[3].waitingTime == 4);

    std::cout << "Preemptive Priority unit tests passed successfully!\n";
    return 0;
}
