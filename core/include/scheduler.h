#ifndef SCHEDULER_H
#define SCHEDULER_H


#include <vector>
#include "process.h"


void fcfs(std::vector<Process>& processes);
void sjf(std::vector<Process>& processes);


#endif
