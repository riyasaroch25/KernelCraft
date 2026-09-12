#ifndef DISK_COMPARISON_H
#define DISK_COMPARISON_H

#include "DiskScheduler.h"

class DiskComparison
{
public:
    void compare(int requests[], int n, int head,
                 int diskSize, int direction);
};

#endif