<<<<<<< HEAD
#include <fstream>
#include <iostream>
#include <limits>
#include <vector>
=======
#include <iostream>
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
#include <string>

#include "Process/Process.h"

#include "Scheduling/FCFS.h"
#include "Scheduling/SJF.h"
#include "Scheduling/PriorityScheduler.h"
#include "Scheduling/RoundRobin.h"
#include "Scheduling/SchedulingComparison.h"

#include "FileSystem/FileSystem.h"

<<<<<<< HEAD
#include "Memory/FIFO.h"
#include "Memory/LRU.h"
#include "Memory/Optimal.h"
#include "Memory/PageReplacementComparison.h"
#include "Memory/MemoryAllocation.h"

#include "Deadlock/DeadlockDetector.h"

#include "DiskScheduling/DiskScheduler.h"
#include "DiskScheduling/DiskComparison.h"

#include "Persistence/SessionData.h"
#include "Persistence/PersistenceManager.h"

using namespace std;

// Active data for every module lives for the whole run, so it can be saved
// from the Data Persistence menu and reused when a module menu is reopened.
static KernelSession session;
static PersistenceManager persistence;

=======
#include "DiskScheduling/DiskScheduler.h"
#include "DiskScheduling/DiskComparison.h"

using namespace std;

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
void processMenu();
void cpuMenu();
void memoryMenu();
void pageReplacementMenu();
void deadlockMenu();
void fileSystemMenu();
void diskMenu();
<<<<<<< HEAD
void persistenceMenu();
bool confirmExit();

// Reads a menu choice. Returns false at end of input so menus can close
// instead of looping forever; bad input becomes the invalid choice -1.
bool readChoice(int& choice)
{
    if (cin >> choice)
        return true;

    if (cin.eof())
        return false;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    choice = -1;
    return true;
}

bool confirm(const string& question)
{
    string answer;

    cout << question << " (y/n): ";

    if (!(cin >> answer))
        return false;

    return answer == "y" || answer == "Y" || answer == "yes" || answer == "YES";
}

void markModified(DataModule module)
{
    session.modified[module] = true;
}

// Asks whether to reuse the module's active data.
// Returns 1 = use current data, 2 = enter new data, 0 = back to main menu.
int chooseInputSource(DataModule module)
{
    if (!session.hasData(module))
        return 2;

    cout << "Current data: " << session.describe(module)
         << (session.modified[module] ? " (unsaved changes)" : "") << "\n";
    cout << "1. Use current data\n";
    cout << "2. Enter new data\n";
    cout << "3. Back to Main Menu\n";
    cout << "Enter choice: ";

    int choice;

    if (!readChoice(choice))
        return 0;

    if (choice == 1)
        return 1;

    if (choice == 2)
    {
        if (session.modified[module] &&
            !confirm("The current data has unsaved changes and will be replaced. Continue?"))
            return 0;

        return 2;
    }

    if (choice != 3)
        cout << "Invalid choice!\n";

    return 0;
}
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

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
<<<<<<< HEAD
        cout << "8. Data Persistence (Save / Load)\n";
        cout << "9. Exit\n";

        cout << "Enter choice: ";

        if (!readChoice(choice))
        {
            if (session.hasUnsavedChanges())
                cout << "\nInput ended. Unsaved changes were not saved.\n";

            break;
        }
=======
        cout << "8. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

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
<<<<<<< HEAD
            persistenceMenu();
            break;

        case 9:
            if (confirmExit())
                cout << "Exiting KernelCraft...\n";
            else
                choice = 0;
=======
            cout << "Exiting KernelCraft...\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;

        default:
            cout << "Invalid choice!\n";
        }

<<<<<<< HEAD
    } while (choice != 9);
=======
    } while (choice != 8);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    return 0;
}

void processMenu()
{
<<<<<<< HEAD
    ProcessManager& pm = session.processes;
=======
    ProcessManager pm;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD

        if (!readChoice(choice))
            choice = 6;
=======
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        switch (choice)
        {
        case 1:
        {
            Process p;

<<<<<<< HEAD
            cout << "Enter PID (non-negative and unique): ";
=======
            cout << "Enter PID: ";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            cin >> p.pid;

            cout << "Enter Name: ";
            cin >> p.name;

<<<<<<< HEAD
            cout << "Enter Arrival Time (0 or greater): ";
            cin >> p.arrivalTime;

            cout << "Enter Burst Time (greater than 0): ";
            cin >> p.burstTime;

            cout << "Enter Priority (0 or greater): ";
=======
            cout << "Enter Arrival Time: ";
            cin >> p.arrivalTime;

            cout << "Enter Burst Time: ";
            cin >> p.burstTime;

            cout << "Enter Priority: ";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            cin >> p.priority;

            cout << "Enter Status: ";
            cin >> p.status;

<<<<<<< HEAD
            if (p.pid < 0 || p.arrivalTime < 0 || p.burstTime <= 0 || p.priority < 0)
            {
                cout << "Invalid process data. PID, arrival time and priority must be non-negative; burst time must be positive.\n";
            }
            else if (pm.insertProcess(p))
            {
                markModified(MODULE_PROCESS);
                cout << "Process inserted successfully.\n";
            }
            else
            {
                cout << "A process with this PID already exists. Use a unique PID.\n";
            }
=======
            pm.insertProcess(p);

            cout << "Process inserted successfully.\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 2:
        {
            int pid;

            cout << "Enter PID to delete: ";
            cin >> pid;

            if (pm.deleteProcess(pid))
<<<<<<< HEAD
            {
                markModified(MODULE_PROCESS);
                cout << "Process deleted successfully.\n";
            }
=======
                cout << "Process deleted successfully.\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD
            {
                markModified(MODULE_PROCESS);
                cout << "Status updated successfully.\n";
            }
=======
                cout << "Status updated successfully.\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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

<<<<<<< HEAD
// Reads a new CPU process list. Returns false (leaving active data unchanged) on invalid input.
bool enterCpuProcesses()
{
    int n;

=======
void cpuMenu()
{
    int n;

    cout << "\n===== CPU SCHEDULING =====\n";

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    cout << "Enter number of processes: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of processes.\n";
<<<<<<< HEAD
        return false;
    }

    vector<Process> processes(n);
    vector<int> usedPIDs;
=======
        return;
    }

    Process* processes = new Process[n];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    for (int i = 0; i < n; i++)
    {
        cout << "\nProcess " << i + 1 << endl;

<<<<<<< HEAD
        cout << "PID (non-negative and unique): ";
=======
        cout << "PID: ";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        cin >> processes[i].pid;

        cout << "Name: ";
        cin >> processes[i].name;

<<<<<<< HEAD
        cout << "Arrival Time (0 or greater): ";
        cin >> processes[i].arrivalTime;

        cout << "Burst Time (greater than 0): ";
        cin >> processes[i].burstTime;

        cout << "Priority (0 or greater): ";
        cin >> processes[i].priority;

        processes[i].status = "Ready";

        bool duplicatePID = false;
        for (int existingPID : usedPIDs)
        {
            if (existingPID == processes[i].pid)
            {
                duplicatePID = true;
                break;
            }
        }

        if (processes[i].pid < 0 || duplicatePID ||
            processes[i].arrivalTime < 0 || processes[i].burstTime <= 0 ||
            processes[i].priority < 0)
        {
            cout << "Invalid process data. Use unique non-negative PIDs, "
                    "non-negative arrival times and priorities, and positive burst times.\n";
            cout << "Returning to the main menu. Please enter valid process data.\n";
            return false;
        }

        usedPIDs.push_back(processes[i].pid);
    }

    session.cpu.processes = processes;
    session.cpu.algorithm = "NONE";
    session.cpu.quantum = 0;
    markModified(MODULE_CPU);
    return true;
}

void recordCpuRun(const string& algorithm, int quantum)
{
    if (session.cpu.algorithm != algorithm || session.cpu.quantum != quantum)
    {
        session.cpu.algorithm = algorithm;
        session.cpu.quantum = quantum;
        markModified(MODULE_CPU);
    }
}

void cpuMenu()
{
    cout << "\n===== CPU SCHEDULING =====\n";

    int managedCount = session.processes.count();

    if (session.hasData(MODULE_CPU) || managedCount > 0)
    {
        if (session.hasData(MODULE_CPU))
            cout << "Current data: " << session.describe(MODULE_CPU)
                 << (session.modified[MODULE_CPU] ? " (unsaved changes)" : "") << "\n";

        if (session.hasData(MODULE_CPU))
            cout << "1. Use current data\n";

        cout << "2. Enter new data\n";

        if (managedCount > 0)
            cout << "3. Use the " << managedCount << " process(es) from Process Management\n";

        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";

        int source;

        if (!readChoice(source) || source == 4)
            return;

        bool replacing = source == 2 || (source == 3 && managedCount > 0);

        if (replacing && session.modified[MODULE_CPU] &&
            !confirm("The current CPU data has unsaved changes and will be replaced. Continue?"))
            return;

        if (source == 1 && session.hasData(MODULE_CPU))
        {
            // Keep the current data.
        }
        else if (source == 2)
        {
            if (!enterCpuProcesses())
                return;
        }
        else if (source == 3 && managedCount > 0)
        {
            vector<Process> copied;

            for (const ProcessNode* node = session.processes.getHead(); node != nullptr; node = node->next)
                copied.push_back(node->process);

            session.cpu.processes = copied;
            session.cpu.algorithm = "NONE";
            session.cpu.quantum = 0;
            markModified(MODULE_CPU);
            cout << "Copied " << managedCount << " process(es) from Process Management.\n";
        }
        else
        {
            cout << "Invalid choice!\n";
            return;
        }
    }
    else if (!enterCpuProcesses())
    {
        return;
    }

    int n = static_cast<int>(session.cpu.processes.size());
=======
        cout << "Arrival Time: ";
        cin >> processes[i].arrivalTime;

        cout << "Burst Time: ";
        cin >> processes[i].burstTime;

        cout << "Priority: ";
        cin >> processes[i].priority;

        processes[i].status = "Ready";
    }

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    int choice;

    do
    {
<<<<<<< HEAD
        // Algorithms receive a copy so a run can never change the active data.
        vector<Process> processes = session.cpu.processes;

=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        cout << "\n===== CPU SCHEDULING MENU =====\n";
        cout << "1. FCFS\n";
        cout << "2. SJF\n";
        cout << "3. Priority Scheduling\n";
        cout << "4. Round Robin\n";
        cout << "5. Compare All Algorithms\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
<<<<<<< HEAD

        if (!readChoice(choice))
            choice = 6;
=======
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        switch (choice)
        {
        case 1:
        {
            FCFS fcfs;
<<<<<<< HEAD
            fcfs.run(processes.data(), n);
            recordCpuRun("FCFS", 0);
=======
            fcfs.run(processes, n);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 2:
        {
            SJF sjf;
<<<<<<< HEAD
            sjf.run(processes.data(), n);
            recordCpuRun("SJF", 0);
=======
            sjf.run(processes, n);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 3:
        {
            PriorityScheduler priority;
<<<<<<< HEAD
            priority.run(processes.data(), n);
            recordCpuRun("PRIORITY", 0);
=======
            priority.run(processes, n);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD
            rr.run(processes.data(), n, quantum);
            recordCpuRun("RR", quantum);
=======
            rr.run(processes, n, quantum);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD
            comparison.compare(processes.data(), n, quantum);
=======
            comparison.compare(processes, n, quantum);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 6:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);
<<<<<<< HEAD
}

// Reads new memory blocks and process sizes. Returns false on invalid input.
bool enterMemoryData()
{
    int n;

=======

    delete[] processes;
}

void memoryMenu()
{
    int n;

    cout << "\n===== MEMORY MANAGEMENT =====\n";

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    cout << "Enter number of memory blocks: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of blocks.\n";
<<<<<<< HEAD
        return false;
    }

    vector<int> blocks(n);
=======
        return;
    }

    int* blocks = new int[n];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "\nEnter memory block sizes:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Block " << i + 1 << ": ";
        cin >> blocks[i];
<<<<<<< HEAD
        if (blocks[i] <= 0)
        {
            cout << "Block size must be positive.\n";
            return false;
        }
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    }

    int processCount;

    cout << "\nEnter number of processes: ";
    cin >> processCount;

    if (processCount <= 0)
    {
        cout << "Invalid number of processes.\n";
<<<<<<< HEAD
        return false;
    }

    vector<int> processes(processCount);
=======
        delete[] blocks;
        return;
    }

    int* processes = new int[processCount];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "\nEnter process memory requirements:\n";

    for (int i = 0; i < processCount; i++)
    {
        cout << "Process " << i + 1 << ": ";
        cin >> processes[i];
<<<<<<< HEAD
        if (processes[i] <= 0)
        {
            cout << "Process memory requirement must be positive.\n";
            return false;
        }
    }

    session.memory.blocks = blocks;
    session.memory.processes = processes;
    session.memory.algorithm = "NONE";
    session.memory.allocation.clear();
    markModified(MODULE_MEMORY);
    return true;
}

// Stores the algorithm and the resulting allocation (1-based block, 0 = none).
void recordMemoryRun(const string& algorithm, int strategy)
{
    MemoryData& memory = session.memory;
    vector<int> allocation(memory.processes.size(), -1);

    MemoryAllocation::computeAllocation(memory.blocks.data(), static_cast<int>(memory.blocks.size()),
                                        memory.processes.data(), static_cast<int>(memory.processes.size()),
                                        strategy, allocation.data());

    for (int& block : allocation)
        block += 1;

    if (memory.algorithm != algorithm || memory.allocation != allocation)
    {
        memory.algorithm = algorithm;
        memory.allocation = allocation;
        markModified(MODULE_MEMORY);
    }
}

void memoryMenu()
{
    cout << "\n===== MEMORY MANAGEMENT =====\n";

    int source = chooseInputSource(MODULE_MEMORY);

    if (source == 0 || (source == 2 && !enterMemoryData()))
        return;

    const int* blocks = session.memory.blocks.data();
    const int* processes = session.memory.processes.data();
    int n = static_cast<int>(session.memory.blocks.size());
    int processCount = static_cast<int>(session.memory.processes.size());
=======
    }

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    int choice;

    do
    {
        cout << "\n===== MEMORY ALLOCATION =====\n";
        cout << "1. First Fit\n";
        cout << "2. Best Fit\n";
        cout << "3. Worst Fit\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";
<<<<<<< HEAD

        if (!readChoice(choice))
            choice = 4;
=======
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        switch (choice)
        {
        case 1:
<<<<<<< HEAD
        {
            MemoryAllocation allocator;
            allocator.firstFit(blocks, n, processes, processCount);
            recordMemoryRun("FIRST_FIT", 1);
            break;
        }

        case 2:
        {
            MemoryAllocation allocator;
            allocator.bestFit(blocks, n, processes, processCount);
            recordMemoryRun("BEST_FIT", 2);
            break;
        }

        case 3:
        {
            MemoryAllocation allocator;
            allocator.worstFit(blocks, n, processes, processCount);
            recordMemoryRun("WORST_FIT", 3);
            break;
        }
=======
            // Call your First Fit implementation here
            break;

        case 2:
            // Call your Best Fit implementation here
            break;

        case 3:
            // Call your Worst Fit implementation here
            break;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        case 4:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);
<<<<<<< HEAD
}

// Reads a new reference string and frame count. Returns false on invalid input.
bool enterPageData()
{
    int n;

=======

    delete[] blocks;
    delete[] processes;
}

void pageReplacementMenu()
{
    int n;

    cout << "\n===== PAGE REPLACEMENT =====\n";

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    cout << "Enter number of page references: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of references.\n";
<<<<<<< HEAD
        return false;
    }

    vector<int> pages(n);
=======
        return;
    }

    int* pages = new int[n];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "Enter page reference string:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];
<<<<<<< HEAD

        if (pages[i] < 0)
        {
            cout << "Page numbers must be 0 or greater.\n";
            return false;
        }
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    }

    int frames;

    cout << "Enter number of frames: ";
    cin >> frames;

    if (frames <= 0)
    {
        cout << "Invalid number of frames.\n";
<<<<<<< HEAD
        return false;
    }

    session.paging.references = pages;
    session.paging.frames = frames;
    session.paging.algorithm = "NONE";
    markModified(MODULE_PAGING);
    return true;
}

void recordPagingRun(const string& algorithm)
{
    if (session.paging.algorithm != algorithm)
    {
        session.paging.algorithm = algorithm;
        markModified(MODULE_PAGING);
    }
}

void pageReplacementMenu()
{
    cout << "\n===== PAGE REPLACEMENT =====\n";

    int source = chooseInputSource(MODULE_PAGING);

    if (source == 0 || (source == 2 && !enterPageData()))
        return;

    int n = static_cast<int>(session.paging.references.size());
    int frames = session.paging.frames;
=======
        delete[] pages;
        return;
    }

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    int choice;

    do
    {
<<<<<<< HEAD
        vector<int> pages = session.paging.references;

=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        cout << "\n===== PAGE REPLACEMENT MENU =====\n";
        cout << "1. FIFO\n";
        cout << "2. LRU\n";
        cout << "3. Optimal\n";
        cout << "4. Compare All\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter choice: ";
<<<<<<< HEAD

        if (!readChoice(choice))
            choice = 5;
=======
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        switch (choice)
        {
        case 1:
<<<<<<< HEAD
        {
            FIFO fifo;
            fifo.run(pages.data(), n, frames);
            recordPagingRun("FIFO");
            break;
        }

        case 2:
        {
            LRU lru;
            lru.run(pages.data(), n, frames);
            recordPagingRun("LRU");
            break;
        }

        case 3:
        {
            Optimal optimal;
            optimal.run(pages.data(), n, frames);
            recordPagingRun("OPTIMAL");
            break;
        }

        case 4:
        {
            PageReplacementComparison comparison;
            comparison.compare(pages.data(), n, frames);
            break;
        }
=======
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
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        case 5:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);
<<<<<<< HEAD
}

void runDeadlockDetection(const DeadlockData& data)
{
    int edges = static_cast<int>(data.edges.size());
    int (*edgeList)[2] = new int[edges][2];

    for (int i = 0; i < edges; i++)
    {
        edgeList[i][0] = data.edges[i].source;
        edgeList[i][1] = data.edges[i].destination;
    }

    DeadlockDetector detector;
    detector.run(data.vertices, edgeList, edges);

    delete[] edgeList;
=======

    delete[] pages;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
}

void deadlockMenu()
{
<<<<<<< HEAD
    cout << "\n===== DEADLOCK DETECTION =====\n";

    int source = chooseInputSource(MODULE_DEADLOCK);

    if (source == 0)
        return;

    if (source == 1)
    {
        runDeadlockDetection(session.deadlock);
        return;
    }

    int vertices;
    int edges;

=======
    int vertices;
    int edges;

    cout << "\n===== DEADLOCK DETECTION =====\n";

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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

<<<<<<< HEAD
    DeadlockData data;
    data.vertices = vertices;
=======
    int (*edgeList)[2] = new int[edges][2];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "\nEnter edges (source destination):\n";

    for (int i = 0; i < edges; i++)
    {
<<<<<<< HEAD
        DeadlockEdge edge;

        cout << "Edge " << i + 1 << ": ";
        cin >> edge.source >> edge.destination;
        data.edges.push_back(edge);
    }

    runDeadlockDetection(data);

    // Keep the graph only if the detector could use it (it explains any problem above).
    ModuleSnapshot check;
    check.module = MODULE_DEADLOCK;
    check.deadlock = data;
    string error;

    if (validateSnapshot(check, error))
    {
        session.deadlock = data;
        markModified(MODULE_DEADLOCK);
    }
=======
        cout << "Edge " << i + 1 << ": ";
        cin >> edgeList[i][0] >> edgeList[i][1];
    }

    // Your DeadlockDetector call goes here.

    delete[] edgeList;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
}

void fileSystemMenu()
{
<<<<<<< HEAD
    FileSystem& fs = session.fileSystem;
=======
    FileSystem fs;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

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
<<<<<<< HEAD

        if (!readChoice(choice))
            choice = 6;
=======
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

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
<<<<<<< HEAD
            {
                markModified(MODULE_FILESYSTEM);
                cout << "Directory created successfully.\n";
            }
=======
                cout << "Directory created successfully.\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD
            {
                markModified(MODULE_FILESYSTEM);
                cout << "File created successfully.\n";
            }
=======
                cout << "File created successfully.\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD
            {
                markModified(MODULE_FILESYSTEM);
                cout << "Deleted successfully.\n";
            }
=======
                cout << "Deleted successfully.\n";
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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

<<<<<<< HEAD
// Reads new disk requests and settings. Returns false on invalid input.
bool enterDiskData()
{
    int n;

    cout << "Enter number of requests: ";
    cin >> n;

    if (n <= 0 || n > 10000)
    {
        cout << "Invalid number of requests. Enter a value between 1 and 10000.\n";
        return false;
    }

    vector<int> requests(n);
=======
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
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "Enter disk requests:\n";

    for (int i = 0; i < n; i++)
    {
<<<<<<< HEAD
        if (!(cin >> requests[i]))
        {
            cout << "Invalid request input.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return false;
        }
=======
        cin >> requests[i];
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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

<<<<<<< HEAD
    if (diskSize <= 0 || head < 0 || head >= diskSize)
    {
        cout << "Invalid disk size or head position. Disk size must be positive and head must be within the disk.\n";
        return false;
    }

    for (int i = 0; i < n; ++i)
    {
        if (requests[i] < 0 || requests[i] >= diskSize)
        {
            cout << "Invalid request position: " << requests[i] << ". Each request must be between 0 and " << diskSize - 1 << ".\n";
            return false;
        }
=======
    if (head < 0 || head >= diskSize)
    {
        cout << "Invalid head position.\n";
        delete[] requests;
        return;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    }

    if (direction != 0 && direction != 1)
    {
        cout << "Invalid direction.\n";
<<<<<<< HEAD
        return false;
    }

    session.disk.requests = requests;
    session.disk.head = head;
    session.disk.diskSize = diskSize;
    session.disk.direction = direction;
    session.disk.algorithm = "NONE";
    markModified(MODULE_DISK);
    return true;
}

void recordDiskRun(const string& algorithm)
{
    if (session.disk.algorithm != algorithm)
    {
        session.disk.algorithm = algorithm;
        markModified(MODULE_DISK);
    }
}

void diskMenu()
{
    cout << "\n===== DISK SCHEDULING =====\n";

    int source = chooseInputSource(MODULE_DISK);

    if (source == 0 || (source == 2 && !enterDiskData()))
        return;

    int n = static_cast<int>(session.disk.requests.size());
    int head = session.disk.head;
    int diskSize = session.disk.diskSize;
    int direction = session.disk.direction;
=======
        delete[] requests;
        return;
    }

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    int choice;

    do
    {
<<<<<<< HEAD
        vector<int> requests = session.disk.requests;

=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
        cout << "\n===== DISK SCHEDULING MENU =====\n";
        cout << "1. FCFS\n";
        cout << "2. SSTF\n";
        cout << "3. SCAN\n";
        cout << "4. C-SCAN\n";
        cout << "5. Compare All\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
<<<<<<< HEAD

        if (!readChoice(choice))
            choice = 6;
=======
        cin >> choice;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

        DiskScheduler scheduler;

        switch (choice)
        {
        case 1:
        {
            DiskResult result =
<<<<<<< HEAD
                scheduler.FCFS(requests.data(), n, head);
=======
                scheduler.FCFS(requests, n, head);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

<<<<<<< HEAD
            recordDiskRun("FCFS");
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 2:
        {
            DiskResult result =
<<<<<<< HEAD
                scheduler.SSTF(requests.data(), n, head);
=======
                scheduler.SSTF(requests, n, head);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

<<<<<<< HEAD
            recordDiskRun("SSTF");
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 3:
        {
            DiskResult result =
                scheduler.SCAN(
<<<<<<< HEAD
                    requests.data(),
=======
                    requests,
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
                    n,
                    head,
                    diskSize,
                    direction
                );

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

<<<<<<< HEAD
            recordDiskRun("SCAN");
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 4:
        {
            DiskResult result =
                scheduler.CSCAN(
<<<<<<< HEAD
                    requests.data(),
=======
                    requests,
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
                    n,
                    head,
                    diskSize,
                    direction
                );

            cout << "Total Head Movement: "
                 << result.totalHeadMovement << endl;

<<<<<<< HEAD
            recordDiskRun("C-SCAN");
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
            break;
        }

        case 5:
        {
            DiskComparison comparison;

            comparison.compare(
<<<<<<< HEAD
                requests.data(),
=======
                requests,
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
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
<<<<<<< HEAD
}


/* ---------- Data persistence ---------- */

string savedSummary(DataModule module)
{
    if (!persistence.hasSavedData(module))
        return "none";

    ModuleSnapshot snapshot;
    PersistenceResult read = persistence.readSaved(module, snapshot);

    if (!read.ok)
        return "damaged file (see View saved data)";

    string savedAt = snapshot.savedAt;
    size_t t = savedAt.find('T');

    if (t != string::npos)
        savedAt[t] = ' ';

    return describeSnapshot(snapshot) + ", saved " + savedAt;
}

void printPersistenceStatus()
{
    cout << "\n===== DATA PERSISTENCE =====\n";
    cout << "Storage folder: " << persistence.storageDirectory() << "\n\n";

    for (int i = 0; i < MODULE_COUNT; i++)
    {
        DataModule module = static_cast<DataModule>(i);

        cout << i + 1 << ". " << moduleTitle(module) << "\n";
        cout << "     Active: " << session.describe(module)
             << (session.modified[module] ? "  * unsaved changes" : "") << "\n";
        cout << "     Saved:  " << savedSummary(module) << "\n";
    }

    cout << "\n";
}

void printResults(const vector<PersistenceResult>& results)
{
    for (const PersistenceResult& result : results)
        cout << (result.ok ? "[OK] " : "[FAILED] ") << result.message << "\n";
}

// Returns a module, MODULE_COUNT for "all modules", or -1 to cancel.
int chooseModule(const string& action)
{
    cout << "\n" << action << " which module?\n";

    for (int i = 0; i < MODULE_COUNT; i++)
        cout << i + 1 << ". " << moduleTitle(static_cast<DataModule>(i)) << "\n";

    cout << MODULE_COUNT + 1 << ". All modules\n";
    cout << "0. Cancel\n";
    cout << "Enter choice: ";

    int choice;

    if (!readChoice(choice) || choice == 0)
        return -1;

    if (choice < 1 || choice > MODULE_COUNT + 1)
    {
        cout << "Invalid choice!\n";
        return -1;
    }

    return choice - 1;
}

string joinTitles(const vector<DataModule>& modules)
{
    string text;

    for (size_t i = 0; i < modules.size(); i++)
        text += (i ? ", " : "") + string(moduleTitle(modules[i]));

    return text;
}

void saveMenu()
{
    int selected = chooseModule("Save");

    if (selected < 0)
        return;

    if (selected < MODULE_COUNT)
    {
        DataModule module = static_cast<DataModule>(selected);

        if (!session.hasData(module))
        {
            cout << moduleTitle(module) << " has no active data to save.\n";
            return;
        }

        if (persistence.hasSavedData(module))
        {
            cout << "Saved copy: " << savedSummary(module) << "\n";
            cout << "Active data: " << session.describe(module) << "\n";

            if (!confirm("Overwrite the saved copy with the active data?"))
            {
                cout << "Save cancelled. The saved copy was not changed.\n";
                return;
            }
        }

        printResults(vector<PersistenceResult>(1, persistence.saveData(module, session)));
        return;
    }

    vector<DataModule> toSave, toOverwrite;

    for (int i = 0; i < MODULE_COUNT; i++)
    {
        DataModule module = static_cast<DataModule>(i);

        if (!session.hasData(module))
            continue;

        toSave.push_back(module);

        if (persistence.hasSavedData(module))
            toOverwrite.push_back(module);
    }

    if (toSave.empty())
    {
        cout << "No module has active data to save.\n";
        return;
    }

    cout << "Modules with active data: " << joinTitles(toSave) << "\n";

    if (!toOverwrite.empty())
        cout << "This will overwrite the saved copies of: " << joinTitles(toOverwrite) << "\n";

    if (!confirm("Save all of these modules?"))
    {
        cout << "Save cancelled. Nothing was written.\n";
        return;
    }

    printResults(persistence.saveAllData(session));
}

void loadMenu()
{
    int selected = chooseModule("Load");

    if (selected < 0)
        return;

    if (selected < MODULE_COUNT)
    {
        DataModule module = static_cast<DataModule>(selected);
        ModuleSnapshot snapshot;
        PersistenceResult read = persistence.readSaved(module, snapshot);

        // Report a missing or damaged file before asking anything.
        if (!read.ok)
        {
            printResults(vector<PersistenceResult>(1, read));
            return;
        }

        cout << "Saved copy: " << savedSummary(module) << "\n";

        if (session.hasData(module))
        {
            cout << "Loading replaces the active data: " << session.describe(module)
                 << (session.modified[module] ? " (it has unsaved changes)" : "") << "\n";

            if (!confirm("Replace the active data with the saved copy?"))
            {
                cout << "Load cancelled. Active data was not changed.\n";
                return;
            }
        }

        printResults(vector<PersistenceResult>(1, persistence.loadData(module, session)));
        return;
    }

    vector<DataModule> available, replaced;

    for (int i = 0; i < MODULE_COUNT; i++)
    {
        DataModule module = static_cast<DataModule>(i);

        if (!persistence.hasSavedData(module))
            continue;

        available.push_back(module);

        if (session.hasData(module))
            replaced.push_back(module);
    }

    if (available.empty())
    {
        cout << "There is no saved data in " << persistence.storageDirectory() << ".\n";
        return;
    }

    cout << "Saved modules: " << joinTitles(available) << "\n";

    if (!replaced.empty())
    {
        cout << "This will replace the active data of: " << joinTitles(replaced) << "\n";

        if (!confirm("Load all saved modules?"))
        {
            cout << "Load cancelled. Active data was not changed.\n";
            return;
        }
    }

    printResults(persistence.loadAllData(session));
}

void viewMenu()
{
    int selected = chooseModule("View saved data for");

    if (selected < 0)
        return;

    bool any = false;

    for (int i = 0; i < MODULE_COUNT; i++)
    {
        if (selected != MODULE_COUNT && selected != i)
            continue;

        DataModule module = static_cast<DataModule>(i);
        PersistenceResult result = persistence.viewSavedData(module, cout);

        if (result.ok)
            any = true;
        else if (selected != MODULE_COUNT || persistence.hasSavedData(module))
            cout << "\n" << result.message << "\n";
    }

    if (selected == MODULE_COUNT && !any)
        cout << "\nThere is no saved data in " << persistence.storageDirectory() << ".\n";
}

void clearMenu()
{
    int selected = chooseModule("Clear saved data for");

    if (selected < 0)
        return;

    if (selected < MODULE_COUNT)
    {
        DataModule module = static_cast<DataModule>(selected);

        if (!persistence.hasSavedData(module))
        {
            cout << "No saved data for " << moduleTitle(module) << "; nothing to clear.\n";
            return;
        }

        cout << "This deletes " << persistence.filePath(module) << " (" << savedSummary(module) << ").\n";
        cout << "Active data is not affected.\n";

        if (!confirm("Delete this saved data permanently?"))
        {
            cout << "Clear cancelled.\n";
            return;
        }

        printResults(vector<PersistenceResult>(1, persistence.clearSavedData(module)));
        return;
    }

    vector<DataModule> saved;

    for (int i = 0; i < MODULE_COUNT; i++)
        if (persistence.hasSavedData(static_cast<DataModule>(i)))
            saved.push_back(static_cast<DataModule>(i));

    if (saved.empty())
    {
        cout << "There is no saved data to clear.\n";
        return;
    }

    cout << "This deletes the saved data of: " << joinTitles(saved) << "\n";
    cout << "Active data is not affected. Type CLEAR to confirm: ";

    string answer;

    if (!(cin >> answer) || answer != "CLEAR")
    {
        cout << "Clear cancelled. No saved data was deleted.\n";
        return;
    }

    vector<PersistenceResult> results;

    for (DataModule module : saved)
        results.push_back(persistence.clearSavedData(module));

    printResults(results);
}

bool readPath(const string& prompt, string& path)
{
    cout << prompt;
    cin >> ws;

    if (!getline(cin, path) || path.empty())
        return false;

    // Allow paths pasted with surrounding quotes.
    if (path.size() >= 2 && path[0] == '"' && path[path.size() - 1] == '"')
        path = path.substr(1, path.size() - 2);

    return !path.empty();
}

void exportMenu()
{
    string path;

    if (!readPath("Export all saved data to file (e.g. kernelcraft-data.kcd): ", path))
        return;

    ifstream existing(path.c_str());

    if (existing.good() && !confirm("That file already exists. Overwrite it?"))
    {
        cout << "Export cancelled.\n";
        return;
    }

    printResults(vector<PersistenceResult>(1, persistence.exportAll(path)));
}

void importMenu()
{
    string path;

    if (!readPath("Path of the .kcd file to import: ", path))
        return;

    vector<ModuleSnapshot> sections;
    PersistenceResult read = persistence.readDataFile(path, sections);

    if (!read.ok)
    {
        printResults(vector<PersistenceResult>(1, read));
        cout << "Nothing was imported.\n";
        return;
    }

    vector<PersistenceResult> results;

    for (const ModuleSnapshot& snapshot : sections)
    {
        if (persistence.hasSavedData(snapshot.module))
        {
            cout << moduleTitle(snapshot.module) << " already has saved data (" << savedSummary(snapshot.module) << ").\n";

            if (!confirm("Overwrite it with the imported copy (" + describeSnapshot(snapshot) + ")?"))
            {
                results.push_back({false, string(moduleTitle(snapshot.module)) + " skipped; its saved copy was kept."});
                continue;
            }
        }

        results.push_back(persistence.storeSnapshot(snapshot));
    }

    printResults(results);
    cout << "Imported data is stored as saved data. Use Load data to make it active.\n";
}

void persistenceMenu()
{
    int choice;

    do
    {
        printPersistenceStatus();

        cout << "1. Save data\n";
        cout << "2. Load data\n";
        cout << "3. View saved data\n";
        cout << "4. Clear saved data\n";
        cout << "5. Export saved data to one file\n";
        cout << "6. Import a .kcd data file\n";
        cout << "7. Back to Main Menu\n";
        cout << "Enter choice: ";

        if (!readChoice(choice))
            choice = 7;

        switch (choice)
        {
        case 1:
            saveMenu();
            break;

        case 2:
            loadMenu();
            break;

        case 3:
            viewMenu();
            break;

        case 4:
            clearMenu();
            break;

        case 5:
            exportMenu();
            break;

        case 6:
            importMenu();
            break;

        case 7:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);
}

// Offers to save changed modules before exiting. Returns false to stay in the program.
bool confirmExit()
{
    if (!session.hasUnsavedChanges())
        return true;

    vector<DataModule> changed;

    for (int i = 0; i < MODULE_COUNT; i++)
        if (session.modified[i])
            changed.push_back(static_cast<DataModule>(i));

    cout << "\nUnsaved changes in: " << joinTitles(changed) << "\n";
    cout << "1. Save these modules and exit\n";
    cout << "2. Exit without saving\n";
    cout << "3. Cancel\n";
    cout << "Enter choice: ";

    int choice;

    if (!readChoice(choice))
        return true;

    if (choice == 2)
        return true;

    if (choice != 1)
        return false;

    vector<PersistenceResult> results;
    bool allSaved = true;

    for (DataModule module : changed)
    {
        if (!session.hasData(module))
        {
            results.push_back({true, string(moduleTitle(module)) + " is empty now; its saved copy (if any) was kept."});
            continue;
        }

        PersistenceResult result = persistence.saveData(module, session);
        allSaved = allSaved && result.ok;
        results.push_back(result);
    }

    printResults(results);

    if (!allSaved)
    {
        cout << "Some modules were not saved, so KernelCraft will stay open.\n";
        return false;
    }

    return true;
}
=======

    delete[] requests;
}
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
