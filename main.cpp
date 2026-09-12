#include <iostream>
#include <string>

#include "Process/Process.h"

#include "Scheduling/FCFS.h"
#include "Scheduling/SJF.h"
#include "Scheduling/PriorityScheduler.h"
#include "Scheduling/RoundRobin.h"
#include "Scheduling/SchedulingComparison.h"

#include "FileSystem/FileSystem.h"

#include "DiskScheduling/DiskScheduler.h"
#include "DiskScheduling/DiskComparison.h"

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
    int n;

    cout << "\n===== MEMORY MANAGEMENT =====\n";

    cout << "Enter number of memory blocks: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of blocks.\n";
        return;
    }

    int* blocks = new int[n];

    cout << "\nEnter memory block sizes:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Block " << i + 1 << ": ";
        cin >> blocks[i];
    }

    int processCount;

    cout << "\nEnter number of processes: ";
    cin >> processCount;

    if (processCount <= 0)
    {
        cout << "Invalid number of processes.\n";
        delete[] blocks;
        return;
    }

    int* processes = new int[processCount];

    cout << "\nEnter process memory requirements:\n";

    for (int i = 0; i < processCount; i++)
    {
        cout << "Process " << i + 1 << ": ";
        cin >> processes[i];
    }

    int choice;

    do
    {
        cout << "\n===== MEMORY ALLOCATION =====\n";
        cout << "1. First Fit\n";
        cout << "2. Best Fit\n";
        cout << "3. Worst Fit\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            // Call your First Fit implementation here
            break;

        case 2:
            // Call your Best Fit implementation here
            break;

        case 3:
            // Call your Worst Fit implementation here
            break;

        case 4:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    delete[] blocks;
    delete[] processes;
}

void pageReplacementMenu()
{
    int n;

    cout << "\n===== PAGE REPLACEMENT =====\n";

    cout << "Enter number of page references: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of references.\n";
        return;
    }

    int* pages = new int[n];

    cout << "Enter page reference string:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    int frames;

    cout << "Enter number of frames: ";
    cin >> frames;

    if (frames <= 0)
    {
        cout << "Invalid number of frames.\n";
        delete[] pages;
        return;
    }

    int choice;

    do
    {
        cout << "\n===== PAGE REPLACEMENT MENU =====\n";
        cout << "1. FIFO\n";
        cout << "2. LRU\n";
        cout << "3. Optimal\n";
        cout << "4. Compare All\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            // Call FIFO here
            break;

        case 2:
            // Call LRU here
            break;

        case 3:
            // Call Optimal here
            break;

        case 4:
            // Call comparison here
            break;

        case 5:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    delete[] pages;
}

void deadlockMenu()
{
    int vertices;
    int edges;

    cout << "\n===== DEADLOCK DETECTION =====\n";

    cout << "Enter number of processes/vertices: ";
    cin >> vertices;

    if (vertices <= 0)
    {
        cout << "Invalid number of vertices.\n";
        return;
    }

    cout << "Enter number of edges: ";
    cin >> edges;

    if (edges < 0)
    {
        cout << "Invalid number of edges.\n";
        return;
    }

    int (*edgeList)[2] = new int[edges][2];

    cout << "\nEnter edges (source destination):\n";

    for (int i = 0; i < edges; i++)
    {
        cout << "Edge " << i + 1 << ": ";
        cin >> edgeList[i][0] >> edgeList[i][1];
    }

    // Your DeadlockDetector call goes here.

    delete[] edgeList;
}

void fileSystemMenu()
{
    FileSystem fs;

    int choice;

    do
    {
        cout << "\n===== FILE SYSTEM =====\n";
        cout << "1. Create Directory\n";
        cout << "2. Create File\n";
        cout << "3. Search\n";
        cout << "4. Delete\n";
        cout << "5. Display File System\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            string name;
            string parent;

            cout << "Enter directory name: ";
            cin >> name;

            cout << "Enter parent directory: ";
            cin >> parent;

            if (fs.createDirectory(name, parent))
                cout << "Directory created successfully.\n";
            else
                cout << "Failed to create directory.\n";

            break;
        }

        case 2:
        {
            string name;
            string parent;

            cout << "Enter file name: ";
            cin >> name;

            cout << "Enter parent directory: ";
            cin >> parent;

            if (fs.createFile(name, parent))
                cout << "File created successfully.\n";
            else
                cout << "Failed to create file.\n";

            break;
        }

        case 3:
        {
            string name;

            cout << "Enter name to search: ";
            cin >> name;

            if (fs.search(name))
                cout << "Found: " << name << endl;
            else
                cout << "Not found.\n";

            break;
        }

        case 4:
        {
            string name;

            cout << "Enter name to delete: ";
            cin >> name;

            if (fs.remove(name))
                cout << "Deleted successfully.\n";
            else
                cout << "Delete failed.\n";

            break;
        }

        case 5:
            fs.display();
            break;

        case 6:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);
}

void diskMenu()
{
    int n;

    cout << "\n===== DISK SCHEDULING =====\n";

    cout << "Enter number of requests: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of requests.\n";
        return;
    }

    int* requests = new int[n];

    cout << "Enter disk requests:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> requests[i];
    }

    int head;
    int diskSize;
    int direction;

    cout << "Enter initial head position: ";
    cin >> head;

    cout << "Enter disk size: ";
    cin >> diskSize;

    cout << "Enter direction (0 = Left, 1 = Right): ";
    cin >> direction;

    if (head < 0 || head >= diskSize)
    {
        cout << "Invalid head position.\n";
        delete[] requests;
        return;
    }

    if (direction != 0 && direction != 1)
    {
        cout << "Invalid direction.\n";
        delete[] requests;
        return;
    }

    int choice;

    do
    {
        cout << "\n===== DISK SCHEDULING MENU =====\n";
        cout << "1. FCFS\n";
        cout << "2. SSTF\n";
        cout << "3. SCAN\n";
        cout << "4. C-SCAN\n";
        cout << "5. Compare All\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        DiskScheduler scheduler;

        switch (choice)
        {
        case 1:
        {
            DiskResult result =
                scheduler.FCFS(requests, n, head);

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

            break;
        }

        case 2:
        {
            DiskResult result =
                scheduler.SSTF(requests, n, head);

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

            break;
        }

        case 3:
        {
            DiskResult result =
                scheduler.SCAN(
                    requests,
                    n,
                    head,
                    diskSize,
                    direction
                );

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

            break;
        }

        case 4:
        {
            DiskResult result =
                scheduler.CSCAN(
                    requests,
                    n,
                    head,
                    diskSize,
                    direction
                );

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

            break;
        }

        case 5:
        {
            DiskComparison comparison;

            comparison.compare(
                requests,
                n,
                head,
                diskSize,
                direction
            );

            break;
        }

        case 6:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    delete[] requests;
}