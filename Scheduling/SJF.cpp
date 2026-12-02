#include "SJF.h"
#include <iostream>
<<<<<<< HEAD
#include <vector>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

using namespace std;

void SJF::sortProcesses(Process processes[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (processes[j].burstTime > processes[j + 1].burstTime)
            {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

SchedulingResult SJF::run(Process processes[], int n)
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

    cout << "\n===== SJF SCHEDULING =====\n";

    cout << "\nExecution:\n";

    while (completedCount < n)
    {
        int selected = -1;

        for (int i = 0; i < n; i++)
        {
            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime)
            {
                if (selected == -1 ||
                    processes[i].burstTime < processes[selected].burstTime)
                {
                    selected = i;
                }
            }
        }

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

        totalTAT += turnaroundTime;
        totalWT += waitingTime;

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