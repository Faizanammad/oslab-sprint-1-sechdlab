#include "scheduler.h"
#include <algorithm>
#include <limits>
#include <vector>


void sjf(std::vector<Process>& processes) {
    if (processes.empty()) {
        return;
    }


    int n = static_cast<int>(processes.size());
    std::vector<bool> completed(n, false);
    std::vector<Process> scheduledOrder;
    scheduledOrder.reserve(n);


    int currentTime = 0;
    int completedCount = 0;


    while (completedCount < n) {
        int bestIdx = -1;
        int minBurst = std::numeric_limits<int>::max();
        int earliestArrival = std::numeric_limits<int>::max();


        for (int i = 0; i < n; ++i) {
            if (!completed[i] && processes[i].arrivalTime <= currentTime) {
                if (processes[i].burstTime < minBurst ||
                    (processes[i].burstTime == minBurst &&
                     processes[i].arrivalTime < earliestArrival) ||
                    (processes[i].burstTime == minBurst &&
                     processes[i].arrivalTime == earliestArrival &&
                     processes[i].pid < processes[bestIdx].pid)) {
                    minBurst = processes[i].burstTime;
                    earliestArrival = processes[i].arrivalTime;
                    bestIdx = i;
                }
            }
        }


        if (bestIdx == -1) {
            int nextArrival = std::numeric_limits<int>::max();
            for (int i = 0; i < n; ++i) {
                if (!completed[i] && processes[i].arrivalTime < nextArrival) {
                    nextArrival = processes[i].arrivalTime;
                }
            }
            currentTime = nextArrival;
            continue;
        }


        Process& p = processes[bestIdx];
        int startTime = std::max(currentTime, p.arrivalTime);
        p.responseTime = startTime - p.arrivalTime;
        p.completionTime = startTime + p.burstTime;
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;


        currentTime = p.completionTime;
        completed[bestIdx] = true;
        ++completedCount;
        scheduledOrder.push_back(p);
    }


    processes = scheduledOrder;
}
