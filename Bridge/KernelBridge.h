#ifndef KERNEL_BRIDGE_H
#define KERNEL_BRIDGE_H

#include "../Process/Process.h"
#include "../Scheduling/SchedulingResult.h"

class KernelBridge
{
private:
    ProcessManager processManager;

public:
    KernelBridge();

    void addProcess(
        int pid,
        string name,
        int arrivalTime,
        int burstTime,
        int priority
    );

    void displayProcesses();

    SchedulingResult runFCFS(
        Process processes[],
        int n
    );

    SchedulingResult runSJF(
        Process processes[],
        int n
    );

    SchedulingResult runPriority(
        Process processes[],
        int n
    );

    SchedulingResult runRoundRobin(
        Process processes[],
        int n,
        int quantum
    );
};

#endif