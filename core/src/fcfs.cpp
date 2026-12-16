#include "scheduler.h"
#include <algorithm>
#include <vector>


void fcfs(std::vector<Process>& processes) {
    if (processes.empty()) {
        return;
    }


    std::stable_sort(processes.begin(), processes.end(),
                     [](const Process& a, const Process& b) {
                         return a.arrivalTime < b.arrivalTime;
                     });


    int currentTime = 0;


    for (Process& p : processes) {
        int startTime = std::max(currentTime, p.arrivalTime);
        p.responseTime = startTime - p.arrivalTime;
        p.completionTime = startTime + p.burstTime;
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;
        currentTime = p.completionTime;
    }
}
