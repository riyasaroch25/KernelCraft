#include "SchedulingComparison.h"

#include "FCFS.h"
#include "SJF.h"
#include "PriorityScheduler.h"
#include "RoundRobin.h"

#include <iostream>
using namespace std;

void SchedulingComparison::compare(Process processes[], int n, int quantum)
{
    FCFS fcfs;
    SJF sjf;
    PriorityScheduler priority;
    RoundRobin rr;

    SchedulingResult fcfsResult = fcfs.run(processes, n);
    SchedulingResult sjfResult = sjf.run(processes, n);
    SchedulingResult priorityResult = priority.run(processes, n);
    SchedulingResult rrResult = rr.run(processes, n, quantum);

    cout << "\n\n========================================\n";
    cout << "       SCHEDULING COMPARISON\n";
    cout << "========================================\n";

    cout << "\nAlgorithm\tAvg WT\tAvg TAT\n";
    cout << "----------------------------------------\n";

    cout << "FCFS\t\t"
         << fcfsResult.averageWaitingTime << "\t"
         << fcfsResult.averageTurnaroundTime << endl;

    cout << "SJF\t\t"
         << sjfResult.averageWaitingTime << "\t"
         << sjfResult.averageTurnaroundTime << endl;

    cout << "Priority\t"
         << priorityResult.averageWaitingTime << "\t"
         << priorityResult.averageTurnaroundTime << endl;

    cout << "Round Robin\t"
         << rrResult.averageWaitingTime << "\t"
         << rrResult.averageTurnaroundTime << endl;
}