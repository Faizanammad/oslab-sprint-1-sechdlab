#include "scheduler.h"
#include <climits>
#include <vector>

void preemptivePriority(std::vector<Process>& processes) {
    int n = processes.size();
    if (n == 0) return;

    std::vector<int> remainingTime(n);
    std::vector<bool> started(n, false);
    for (int i = 0; i < n; ++i) {
        remainingTime[i] = processes[i].burstTime;
    }

    int completed = 0;
    int currentTime = 0;

    while (completed < n) {
        int idx = -1;
        int highestPriority = INT_MAX;

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrivalTime <= currentTime && remainingTime[i] > 0) {
                if (processes[i].priority < highestPriority) {
                    highestPriority = processes[i].priority;
                    idx = i;
                } else if (processes[i].priority == highestPriority) {
                    if (processes[i].arrivalTime < processes[idx].arrivalTime ||
                        (processes[i].arrivalTime == processes[idx].arrivalTime && processes[i].pid < processes[idx].pid)) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            currentTime++;
            continue;
        }

        if (!started[idx]) {
            processes[idx].responseTime = currentTime - processes[idx].arrivalTime;
            started[idx] = true;
        }

        remainingTime[idx]--;
        currentTime++;

        if (remainingTime[idx] == 0) {
            processes[idx].completionTime = currentTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            completed++;
        }
    }
}
