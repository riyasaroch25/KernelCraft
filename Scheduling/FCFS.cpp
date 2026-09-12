#include "FCFS.h"
#include <iostream>

using namespace std;

SchedulingResult FCFS::run(Process processes[], int n)
{
    Queue q;

    // Add processes to queue
    for (int i = 0; i < n; i++)
    {
        q.enqueue(processes[i]);
    }

    int currentTime = 0;
    float totalWT = 0;
    float totalTAT = 0;

    cout << "\n===== FCFS SCHEDULING =====\n";

    cout << "\nProcess Execution:\n";

    while (!q.isEmpty())
    {
        Process p = q.dequeue();

        // CPU remains idle until process arrives
        if (currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;

        int startTime = currentTime;

        currentTime += p.burstTime;

        int completionTime = currentTime;
        int turnaroundTime = completionTime - p.arrivalTime;
        int waitingTime = turnaroundTime - p.burstTime;

        totalWT += waitingTime;
        totalTAT += turnaroundTime;

        cout << p.name << " : "
             << startTime << " -> "
             << completionTime << endl;
    }

    cout << "\nAverage Waiting Time: "
         << totalWT / n << endl;

    cout << "Average Turnaround Time: "
         << totalTAT / n << endl;

    return {totalWT / n, totalTAT / n};
}