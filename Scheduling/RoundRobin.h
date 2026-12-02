#ifndef ROUND_ROBIN_H
#define ROUND_ROBIN_H

#include "../Process/Process.h"
#include "SchedulingResult.h"

class RoundRobin
{
public:
    SchedulingResult run(Process processes[], int n, int quantum);
};

#endif