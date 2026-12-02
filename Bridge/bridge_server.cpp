#include "KernelBridge.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main()
{
    KernelBridge bridge;

    string line;

    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);

        string command;
        ss >> command;

        // -----------------------------
        // ADD PROCESS
        // -----------------------------

        if (command == "ADD")
        {
            int pid;
            int arrival;
            int burst;
            int priority;
            string name;

            ss >> pid
               >> name
               >> arrival
               >> burst
               >> priority;

            bridge.addProcess(
                pid,
                name,
                arrival,
                burst,
                priority
            );

            cout << "PROCESS_ADDED" << endl;
        }

        // -----------------------------
        // FCFS
        // -----------------------------

        else if (command == "FCFS")
        {
            int n;
            ss >> n;

            Process processes[n];

            for (int i = 0; i < n; i++)
            {
                ss >> processes[i].pid
                   >> processes[i].name
                   >> processes[i].arrivalTime
                   >> processes[i].burstTime
                   >> processes[i].priority;

                processes[i].status = "Ready";
            }

            SchedulingResult result =
                bridge.runFCFS(processes, n);

            cout << "RESULT "
                 << result.averageWaitingTime << " "
                 << result.averageTurnaroundTime
                 << endl;
        }

        // -----------------------------
        // SJF
        // -----------------------------

        else if (command == "SJF")
        {
            int n;
            ss >> n;

            Process processes[n];

            for (int i = 0; i < n; i++)
            {
                ss >> processes[i].pid
                   >> processes[i].name
                   >> processes[i].arrivalTime
                   >> processes[i].burstTime
                   >> processes[i].priority;

                processes[i].status = "Ready";
            }

            SchedulingResult result =
                bridge.runSJF(processes, n);

            cout << "RESULT "
                 << result.averageWaitingTime << " "
                 << result.averageTurnaroundTime
                 << endl;
        }

        // -----------------------------
        // PRIORITY
        // -----------------------------

        else if (command == "PRIORITY")
        {
            int n;
            ss >> n;

            Process processes[n];

            for (int i = 0; i < n; i++)
            {
                ss >> processes[i].pid
                   >> processes[i].name
                   >> processes[i].arrivalTime
                   >> processes[i].burstTime
                   >> processes[i].priority;

                processes[i].status = "Ready";
            }

            SchedulingResult result =
                bridge.runPriority(processes, n);

            cout << "RESULT "
                 << result.averageWaitingTime << " "
                 << result.averageTurnaroundTime
                 << endl;
        }

        // -----------------------------
        // ROUND ROBIN
        // -----------------------------

        else if (command == "RR")
        {
            int n;
            int quantum;

            ss >> n >> quantum;

            Process processes[n];

            for (int i = 0; i < n; i++)
            {
                ss >> processes[i].pid
                   >> processes[i].name
                   >> processes[i].arrivalTime
                   >> processes[i].burstTime
                   >> processes[i].priority;

                processes[i].status = "Ready";
            }

            SchedulingResult result =
                bridge.runRoundRobin(
                    processes,
                    n,
                    quantum
                );

            cout << "RESULT "
                 << result.averageWaitingTime << " "
                 << result.averageTurnaroundTime
                 << endl;
        }

        // -----------------------------
        // EXIT
        // -----------------------------

        else if (command == "EXIT")
        {
            break;
        }

        else
        {
            cout << "UNKNOWN_COMMAND" << endl;
        }
    }

    return 0;
}