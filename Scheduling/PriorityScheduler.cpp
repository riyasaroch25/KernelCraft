#include "PriorityScheduler.h"
#include <iostream>
<<<<<<< HEAD
#include <vector>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

using namespace std;

SchedulingResult PriorityScheduler::run(Process processes[], int n)
{
<<<<<<< HEAD
    if (n <= 0)
    {
        cout << "No processes to schedule.\n";
        return {0, 0};
    }

    vector<bool> completed(n, false);
=======
    bool completed[n] = {false};
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    int currentTime = 0;
    int completedCount = 0;

    float totalWT = 0;
    float totalTAT = 0;

    cout << "\n===== PRIORITY SCHEDULING =====\n";

    cout << "\nExecution:\n";

    while (completedCount < n)
    {
        int selected = -1;

        // Find highest-priority process that has arrived
        for (int i = 0; i < n; i++)
        {
            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime)
            {
                if (selected == -1 ||
                    processes[i].priority < processes[selected].priority)
                {
                    selected = i;
                }
            }
        }

        // CPU idle
        if (selected == -1)
        {
            currentTime++;
            continue;
        }

        int startTime = currentTime;

        currentTime += processes[selected].burstTime;

        int completionTime = currentTime;

        int turnaroundTime =
            completionTime - processes[selected].arrivalTime;

        int waitingTime =
            turnaroundTime - processes[selected].burstTime;

        totalWT += waitingTime;
        totalTAT += turnaroundTime;

        cout << processes[selected].name
             << " : "
             << startTime
             << " -> "
             << completionTime
             << endl;

        completed[selected] = true;
        completedCount++;
    }

    cout << "\nAverage Waiting Time: "
         << totalWT / n << endl;

    cout << "Average Turnaround Time: "
         << totalTAT / n << endl;

    return {totalWT / n, totalTAT / n};
}
