#include "scheduler.h"
#include <algorithm>
#include <queue>
#include <vector>

void roundRobin(std::vector<Process>& processes, int timeQuantum) {
    int n = processes.size();
    if (n == 0 || timeQuantum <= 0) return;

    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if (a.arrivalTime != b.arrivalTime)
            return a.arrivalTime < b.arrivalTime;
        return a.pid < b.pid;
    });

    std::vector<int> remainingTime(n);
    std::vector<bool> started(n, false);
    std::vector<bool> inQueue(n, false);

    for (int i = 0; i < n; ++i) {
        remainingTime[i] = processes[i].burstTime;
    }

    std::queue<int> q;
    int currentTime = processes[0].arrivalTime;
    int completed = 0;

    for (int i = 0; i < n; ++i) {
        if (processes[i].arrivalTime <= currentTime) {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (completed < n) {
        if (q.empty()) {
            for (int i = 0; i < n; ++i) {
                if (remainingTime[i] > 0) {
                    currentTime = processes[i].arrivalTime;
                    q.push(i);
                    inQueue[i] = true;
                    break;
                }
            }
        }

        int idx = q.front();
        q.pop();

        if (!started[idx]) {
            processes[idx].responseTime = currentTime - processes[idx].arrivalTime;
            started[idx] = true;
        }

        int execTime = std::min(timeQuantum, remainingTime[idx]);
        currentTime += execTime;
        remainingTime[idx] -= execTime;

        for (int i = 0; i < n; ++i) {
            if (!inQueue[i] && remainingTime[i] > 0 && processes[i].arrivalTime <= currentTime) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (remainingTime[idx] > 0) {
            q.push(idx);
        } else {
            processes[idx].completionTime = currentTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            completed++;
        }
    }
}
