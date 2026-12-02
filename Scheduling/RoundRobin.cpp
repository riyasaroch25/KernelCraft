#include "RoundRobin.h"
#include "CircularQueue.h"
#include <iostream>
<<<<<<< HEAD
#include <vector>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
using namespace std;

SchedulingResult RoundRobin::run(Process processes[], int n, int quantum)
{
    if (n <= 0 || quantum <= 0)
    {
        cout << "Invalid input.\n";
        return {0, 0};
    }

<<<<<<< HEAD
    vector<int> remainingTime(n);

    for (int i = 0; i < n; i++)
    {
        if (processes[i].burstTime <= 0 || processes[i].arrivalTime < 0)
        {
            cout << "Invalid process data: arrival time must be non-negative "
                    "and burst time must be positive.\n";
            return {0, 0};
        }
        remainingTime[i] = processes[i].burstTime;
    }

    vector<bool> added(n, false);
=======
    int remainingTime[n];

    for (int i = 0; i < n; i++)
        remainingTime[i] = processes[i].burstTime;

    bool added[n] = {false};
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    CircularQueue q;

    int currentTime = 0;
    int completed = 0;

<<<<<<< HEAD
    vector<int> completionTime(n, 0);
    vector<int> waitingTime(n, 0);
    vector<int> turnaroundTime(n, 0);

    struct ExecutionStep
    {
        string processName;
        int startTime;
        int endTime;
    };
    vector<ExecutionStep> executionHistory;
=======
    int completionTime[n] = {0};
    int waitingTime[n] = {0};
    int turnaroundTime[n] = {0};


    string executionProcess[100];
    int executionStart[100];
    int executionEnd[100];

    int executionCount = 0;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "\n===== ROUND ROBIN SCHEDULING =====\n";
    cout << "Time Quantum: " << quantum << endl;

    cout << "\nExecution:\n";

    while (completed < n)
    {
        // Add processes that have arrived
        for (int i = 0; i < n; i++)
        {
            if (!added[i] &&
                processes[i].arrivalTime <= currentTime)
            {
                q.enqueue(processes[i]);
                added[i] = true;
            }
        }

        // CPU idle
        if (q.isEmpty())
        {
            currentTime++;

            continue;
        }

        Process p = q.dequeue();

        int index = -1;

        for (int i = 0; i < n; i++)
        {
            if (processes[i].pid == p.pid)
            {
                index = i;
                break;
            }
        }

<<<<<<< HEAD
        if (index == -1)
        {
            cout << "Internal scheduling error: process was not found.\n";
            return {0, 0};
        }

=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        int startTime = currentTime;

        int executionTime;

        if (remainingTime[index] > quantum)
            executionTime = quantum;
        else
            executionTime = remainingTime[index];

        currentTime += executionTime;
        remainingTime[index] -= executionTime;

<<<<<<< HEAD
        executionHistory.push_back({p.name, startTime, currentTime});
=======
        executionProcess[executionCount] = p.name;
        executionStart[executionCount] = startTime;
        executionEnd[executionCount] = currentTime;

        executionCount++;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        cout << p.name << " : "
            << startTime << " -> "
            << currentTime
            << endl;
        // Add newly arrived processes
        for (int i = 0; i < n; i++)
        {
            if (!added[i] &&
                processes[i].arrivalTime <= currentTime)
            {
                q.enqueue(processes[i]);
                added[i] = true;
            }
        }

        // Process finished
        if (remainingTime[index] == 0)
        {
            completionTime[index] = currentTime;
            turnaroundTime[index] =
                completionTime[index] - processes[index].arrivalTime;

            waitingTime[index] =
                turnaroundTime[index] - processes[index].burstTime;

            completed++;
        }
        else
        {
            // Process gets another turn
            q.enqueue(processes[index]);
        }
    }

    cout << "\n===== GANTT CHART =====\n\n";

<<<<<<< HEAD
    for (const ExecutionStep& step : executionHistory)
    {
        cout << "| " << step.processName << " ";
=======
    for (int i = 0; i < executionCount; i++)
    {
        cout << "| " << executionProcess[i] << " ";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    }

    cout << "|\n";

<<<<<<< HEAD
    cout << executionHistory.front().startTime;

    for (const ExecutionStep& step : executionHistory)
    {
        cout << "    " << step.endTime;
=======
    cout << executionStart[0];

    for (int i = 0; i < executionCount; i++)
    {
        cout << "    " << executionEnd[i];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    }

    cout << "\n";

    float totalWT = 0;
    float totalTAT = 0;

    cout << "\nProcess\tCT\tTAT\tWT\n";
    cout << "-----------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << processes[i].name << "\t"
             << completionTime[i] << "\t"
             << turnaroundTime[i] << "\t"
             << waitingTime[i] << endl;

        totalWT += waitingTime[i];
        totalTAT += turnaroundTime[i];
    }

    cout << "\nAverage Waiting Time: "
         << totalWT / n << endl;

    cout << "Average Turnaround Time: "
         << totalTAT / n << endl;

    return {totalWT / n, totalTAT / n};
}