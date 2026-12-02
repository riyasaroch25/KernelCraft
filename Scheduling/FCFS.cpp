#include "FCFS.h"
<<<<<<< HEAD
#include <algorithm>
#include <iostream>
#include <vector>
=======
#include <iostream>
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

using namespace std;

SchedulingResult FCFS::run(Process processes[], int n)
{
<<<<<<< HEAD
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
=======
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
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    while (!q.isEmpty())
    {
        Process p = q.dequeue();

<<<<<<< HEAD
        // CPU remains idle until the next process arrives.
=======
        // CPU remains idle until process arrives
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        if (currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;

        int startTime = currentTime;
<<<<<<< HEAD
=======

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        currentTime += p.burstTime;

        int completionTime = currentTime;
        int turnaroundTime = completionTime - p.arrivalTime;
        int waitingTime = turnaroundTime - p.burstTime;

        totalWT += waitingTime;
        totalTAT += turnaroundTime;

<<<<<<< HEAD
        cout << p.name << " (PID " << p.pid << "): "
             << startTime << " -> " << completionTime << endl;
    }

    float averageWT = totalWT / n;
    float averageTAT = totalTAT / n;

    cout << "\nAverage Waiting Time: " << averageWT << endl;
    cout << "Average Turnaround Time: " << averageTAT << endl;

    return {averageWT, averageTAT};
}
=======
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
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
