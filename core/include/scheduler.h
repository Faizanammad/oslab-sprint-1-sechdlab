#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include "process.h"

void fcfs(std::vector<Process>& processes);
void sjf(std::vector<Process>& processes);
void roundRobin(std::vector<Process>& processes, int timeQuantum);
void priorityScheduling(std::vector<Process>& processes);
void srtf(std::vector<Process>& processes);
void preemptivePriority(std::vector<Process>& processes);

#endif
