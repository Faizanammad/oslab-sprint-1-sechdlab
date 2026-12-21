#include <cassert>
#include <iostream>
#include <vector>
#include "scheduler.h"

int main() {
    // P1: AT=0, BT=8 -> CT=17, TAT=17, WT=9, RT=0
    // P2: AT=1, BT=4 -> CT=5,  TAT=4,  WT=0, RT=0
    // P3: AT=2, BT=9 -> CT=26, TAT=24, WT=15, RT=15
    // P4: AT=3, BT=5 -> CT=10, TAT=7,  WT=2, RT=2
    std::vector<Process> processes = {
        {1, 0, 8, 0, 0, 0, 0, 0},
        {2, 1, 4, 0, 0, 0, 0, 0},
        {3, 2, 9, 0, 0, 0, 0, 0},
        {4, 3, 5, 0, 0, 0, 0, 0}
    };

    srtf(processes);

    assert(processes[0].completionTime == 17);
    assert(processes[0].waitingTime == 9);

    assert(processes[1].completionTime == 5);
    assert(processes[1].waitingTime == 0);

    assert(processes[2].completionTime == 26);
    assert(processes[2].waitingTime == 15);

    assert(processes[3].completionTime == 10);
    assert(processes[3].waitingTime == 2);

    std::cout << "SRTF unit tests passed successfully!\n";
    return 0;
}
