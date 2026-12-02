#include "KernelBridge.h"

#include "../Scheduling/FCFS.h"
#include "../Scheduling/SJF.h"
#include "../Scheduling/PriorityScheduler.h"
#include "../Scheduling/RoundRobin.h"

using namespace std;


KernelBridge::KernelBridge()
{
}


void KernelBridge::addProcess(
    int pid,
    string name,
    int arrivalTime,
    int burstTime,
    int priority
)
{
    Process p;

    p.pid = pid;
    p.name = name;
    p.arrivalTime = arrivalTime;
    p.burstTime = burstTime;
    p.priority = priority;
    p.status = "Ready";

    processManager.insertProcess(p);
}


void KernelBridge::displayProcesses()
{
    processManager.displayProcesses();
}


SchedulingResult KernelBridge::runFCFS(
    Process processes[],
    int n
)
{
    FCFS scheduler;

    return scheduler.run(
        processes,
        n
    );
}


SchedulingResult KernelBridge::runSJF(
    Process processes[],
    int n
)
{
    SJF scheduler;

    return scheduler.run(
        processes,
        n
    );
}


SchedulingResult KernelBridge::runPriority(
    Process processes[],
    int n
)
{
    PriorityScheduler scheduler;

    return scheduler.run(
        processes,
        n
    );
}


SchedulingResult KernelBridge::runRoundRobin(
    Process processes[],
    int n,
    int quantum
)
{
    RoundRobin scheduler;

    return scheduler.run(
        processes,
        n,
        quantum
    );
}