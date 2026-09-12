#include <iostream>
#include <string>

#include "Process/Process.h"
#include "Scheduling/FCFS.h"
#include "Scheduling/SJF.h"
#include "Scheduling/PriorityScheduler.h"
#include "Scheduling/RoundRobin.h"
#include "Scheduling/SchedulingComparison.h"

using namespace std;

void processMenu();
void cpuMenu();
void memoryMenu();
void pageReplacementMenu();
void deadlockMenu();
void fileSystemMenu();
void diskMenu();

int main()
{
    int choice;

    do
    {
        cout << "\n===== KERNELCRAFT =====\n";
        cout << "1. Process Management\n";
        cout << "2. CPU Scheduling\n";
        cout << "3. Memory Management\n";
        cout << "4. Page Replacement\n";
        cout << "5. Deadlock Detection\n";
        cout << "6. File System\n";
        cout << "7. Disk Scheduling\n";
        cout << "8. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            processMenu();
            break;

        case 2:
            cpuMenu();
            break;

        case 3:
            memoryMenu();
            break;

        case 4:
            pageReplacementMenu();
            break;

        case 5:
            deadlockMenu();
            break;

        case 6:
            fileSystemMenu();
            break;

        case 7:
            diskMenu();
            break;

        case 8:
            cout << "Exiting KernelCraft...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}

void processMenu()
{
    ProcessManager pm;
    int choice;

    do
    {
        cout << "\n===== PROCESS MANAGEMENT =====\n";
        cout << "1. Insert Process\n";
        cout << "2. Delete Process\n";
        cout << "3. Search Process\n";
        cout << "4. Display Processes\n";
        cout << "5. Update Process Status\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            Process p;

            cout << "Enter PID: ";
            cin >> p.pid;

            cout << "Enter Name: ";
            cin >> p.name;

            cout << "Enter Arrival Time: ";
            cin >> p.arrivalTime;

            cout << "Enter Burst Time: ";
            cin >> p.burstTime;

            cout << "Enter Priority: ";
            cin >> p.priority;

            cout << "Enter Status: ";
            cin >> p.status;

            pm.insertProcess(p);

            cout << "Process inserted successfully.\n";
            break;
        }

        case 2:
        {
            int pid;

            cout << "Enter PID to delete: ";
            cin >> pid;

            if (pm.deleteProcess(pid))
                cout << "Process deleted successfully.\n";
            else
                cout << "Process not found.\n";

            break;
        }

        case 3:
        {
            int pid;

            cout << "Enter PID to search: ";
            cin >> pid;

            ProcessNode* result = pm.searchProcess(pid);

            if (result != nullptr)
            {
                cout << "\nProcess Found\n";
                cout << "PID: " << result->process.pid << endl;
                cout << "Name: " << result->process.name << endl;
                cout << "Arrival Time: "
                     << result->process.arrivalTime << endl;
                cout << "Burst Time: "
                     << result->process.burstTime << endl;
                cout << "Priority: "
                     << result->process.priority << endl;
                cout << "Status: "
                     << result->process.status << endl;
            }
            else
            {
                cout << "Process not found.\n";
            }

            break;
        }

        case 4:
            pm.displayProcesses();
            break;

        case 5:
        {
            int pid;
            string status;

            cout << "Enter PID: ";
            cin >> pid;

            cout << "Enter new status: ";
            cin >> status;

            if (pm.updateStatus(pid, status))
                cout << "Status updated successfully.\n";
            else
                cout << "Process not found.\n";

            break;
        }

        case 6:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);
}

void cpuMenu()
{
    int n;

    cout << "\n===== CPU SCHEDULING =====\n";

    cout << "Enter number of processes: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of processes.\n";
        return;
    }

    Process* processes = new Process[n];

    for (int i = 0; i < n; i++)
    {
        cout << "\nProcess " << i + 1 << endl;

        cout << "PID: ";
        cin >> processes[i].pid;

        cout << "Name: ";
        cin >> processes[i].name;

        cout << "Arrival Time: ";
        cin >> processes[i].arrivalTime;

        cout << "Burst Time: ";
        cin >> processes[i].burstTime;

        cout << "Priority: ";
        cin >> processes[i].priority;

        processes[i].status = "Ready";
    }

    int choice;

    do
    {
        cout << "\n===== CPU SCHEDULING MENU =====\n";
        cout << "1. FCFS\n";
        cout << "2. SJF\n";
        cout << "3. Priority Scheduling\n";
        cout << "4. Round Robin\n";
        cout << "5. Compare All Algorithms\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            FCFS fcfs;
            fcfs.run(processes, n);
            break;
        }

        case 2:
        {
            SJF sjf;
            sjf.run(processes, n);
            break;
        }

        case 3:
        {
            PriorityScheduler priority;
            priority.run(processes, n);
            break;
        }

        case 4:
        {
            int quantum;

            cout << "Enter Time Quantum: ";
            cin >> quantum;

            if (quantum <= 0)
            {
                cout << "Invalid time quantum.\n";
                break;
            }

            RoundRobin rr;
            rr.run(processes, n, quantum);
            break;
        }

        case 5:
        {
            int quantum;

            cout << "Enter Time Quantum for Round Robin: ";
            cin >> quantum;

            if (quantum <= 0)
            {
                cout << "Invalid time quantum.\n";
                break;
            }

            SchedulingComparison comparison;
            comparison.compare(processes, n, quantum);
            break;
        }

        case 6:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    delete[] processes;
}

void memoryMenu()
{
    cout << "\n===== MEMORY MANAGEMENT =====\n";
}

void pageReplacementMenu()
{
    cout << "\n===== PAGE REPLACEMENT =====\n";
}

void deadlockMenu()
{
    cout << "\n===== DEADLOCK DETECTION =====\n";
}

void fileSystemMenu()
{
    cout << "\n===== FILE SYSTEM =====\n";
}

void diskMenu()
{
    cout << "\n===== DISK SCHEDULING =====\n";
}