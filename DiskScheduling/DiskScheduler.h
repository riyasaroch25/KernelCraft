#ifndef DISK_SCHEDULER_H
#define DISK_SCHEDULER_H

#include "DiskResult.h"

class DiskScheduler
{
public:
    DiskResult FCFS(int requests[], int n, int head);
    DiskResult SSTF(int requests[], int n, int head);

    DiskResult SCAN(int requests[], int n, int head,
                    int diskSize, int direction);
    
    DiskResult CSCAN(int requests[], int n, int head,
                 int diskSize, int direction);
};

#endif