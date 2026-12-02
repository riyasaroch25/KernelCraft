#include "FCFS.h"
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

SchedulingResult FCFS::run(Process processes[], int n)
{
    cout << "\n===== FCFS SCHEDULING =====\n";

    if (n <= 0 || processes == nullptr)
    {
        cout << "No processes available for scheduling.\n";
        return {0.0f, 0.0f};
    }

    // FCFS must process jobs by arrival time, not by the order entered.
    // stable_sort preserves input order when two processes arrive together.
    vector<Process> orderedProcesses(processes, processes + n);
    stable_sort(orderedProcesses.begin(), orderedProcesses.end(),
                [](const Process &a, const Process &b)
                {
                    return a.arrivalTime < b.arrivalTime;
                });

    Queue q;
    for (const Process &process : orderedProcesses)
    {
        if (process.arrivalTime < 0 || process.burstTime <= 0)
        {
            cout << "Invalid process data. Arrival times must be non-negative "
                    "and burst times must be positive.\n";
            return {0.0f, 0.0f};
        }
        q.enqueue(process);
    }

    int currentTime = 0;
    float totalWT = 0.0f;
    float totalTAT = 0.0f;

    cout << "\nProcess Execution (ordered by arrival time):\n";

    while (!q.isEmpty())
    {
        Process p = q.dequeue();

        // CPU remains idle until the next process arrives.
        if (currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;

        int startTime = currentTime;
        currentTime += p.burstTime;

        int completionTime = currentTime;
        int turnaroundTime = completionTime - p.arrivalTime;
        int waitingTime = turnaroundTime - p.burstTime;

        totalWT += waitingTime;
        totalTAT += turnaroundTime;

        cout << p.name << " (PID " << p.pid << "): "
             << startTime << " -> " << completionTime << endl;
    }

    float averageWT = totalWT / n;
    float averageTAT = totalTAT / n;

    cout << "\nAverage Waiting Time: " << averageWT << endl;
    cout << "Average Turnaround Time: " << averageTAT << endl;

    return {averageWT, averageTAT};
}
