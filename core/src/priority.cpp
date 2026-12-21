#include "scheduler.h"
#include <vector>
#include <climits>

void priorityScheduling(std::vector<Process>& processes) {
    int n = processes.size();
    if (n == 0) return;

    std::vector<bool> completed(n, false);
    int completedCount = 0;
    int currentTime = 0;

    while (completedCount < n) {
        int idx = -1;
        int highestPriority = INT_MAX;

        for (int i = 0; i < n; ++i) {
            if (!completed[i] && processes[i].arrivalTime <= currentTime) {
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
        } else {
            processes[idx].responseTime = currentTime - processes[idx].arrivalTime;
            currentTime += processes[idx].burstTime;
            processes[idx].completionTime = currentTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            completed[idx] = true;
            completedCount++;
        }
    }
}
