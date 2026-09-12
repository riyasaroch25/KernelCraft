#ifndef SJF_H
#define SJF_H

#include "../Process/Process.h"
#include "SchedulingResult.h"

class SJF
{
private:
    void sortProcesses(Process processes[], int n);

public:
    SchedulingResult run(Process processes[], int n);
};

#endif