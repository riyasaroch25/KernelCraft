#ifndef SCHEDULING_COMPARISON_H
#define SCHEDULING_COMPARISON_H

#include "../Process/Process.h"
#include "SchedulingResult.h"

class SchedulingComparison
{
public:
    void compare(Process processes[], int n, int quantum);
};

#endif