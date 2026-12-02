#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include "../Process/Process.h"
#include "SchedulingResult.h"

class PriorityScheduler
{
public:
    SchedulingResult run(Process processes[], int n);
};

#endif