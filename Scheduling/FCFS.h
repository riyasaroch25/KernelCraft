#ifndef FCFS_H
#define FCFS_H

#include "Queue.h"
#include "SchedulingResult.h"

class FCFS
{
public:
    SchedulingResult run(Process processes[], int n);
};

#endif