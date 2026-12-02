#include "MemoryAllocation.h"

#include <iostream>
#include <vector>
using namespace std;

void MemoryAllocation::firstFit(const int blocks[], int blockCount,
                                const int processes[], int processCount)
{
    allocate(blocks, blockCount, processes, processCount, 1, "FIRST FIT");
}

void MemoryAllocation::bestFit(const int blocks[], int blockCount,
                               const int processes[], int processCount)
{
    allocate(blocks, blockCount, processes, processCount, 2, "BEST FIT");
}

void MemoryAllocation::worstFit(const int blocks[], int blockCount,
                                const int processes[], int processCount)
{
    allocate(blocks, blockCount, processes, processCount, 3, "WORST FIT");
}

void MemoryAllocation::allocate(const int blocks[], int blockCount,
                                const int processes[], int processCount,
                                int strategy, const char* strategyName)
{
    // -1 means that a process could not be allocated.
    vector<int> allocation(processCount, -1);
    computeAllocation(blocks, blockCount, processes, processCount, strategy, allocation.data());

    cout << "\n===== " << strategyName << " MEMORY ALLOCATION =====\n";
    cout << "Process\tRequired Size\tAllocated Block\tBlock Size\n";
    cout << "----------------------------------------------------\n";

    for (int i = 0; i < processCount; i++)
    {
        cout << "P" << i + 1 << "\t" << processes[i] << "\t\t";

        if (allocation[i] == -1)
        {
            cout << "Not allocated\t-\n";
        }
        else
        {
            cout << allocation[i] + 1 << "\t\t"
                 << blocks[allocation[i]] << "\n";
        }
    }
}

void MemoryAllocation::computeAllocation(const int blocks[], int blockCount,
                                         const int processes[], int processCount,
                                         int strategy, int allocation[])
{
    vector<bool> blockUsed(blockCount, false);

    for (int i = 0; i < processCount; i++)
        allocation[i] = -1;

    for (int i = 0; i < processCount; i++)
    {
        int chosenBlock = -1;

        for (int j = 0; j < blockCount; j++)
        {
            if (blockUsed[j] || blocks[j] < processes[i])
                continue;

            if (strategy == 1) // First Fit: first suitable block
            {
                chosenBlock = j;
                break;
            }

            if (chosenBlock == -1)
            {
                chosenBlock = j;
            }
            else if (strategy == 2 && blocks[j] < blocks[chosenBlock])
            {
                chosenBlock = j; // Best Fit: smallest suitable block
            }
            else if (strategy == 3 && blocks[j] > blocks[chosenBlock])
            {
                chosenBlock = j; // Worst Fit: largest suitable block
            }
        }

        if (chosenBlock != -1)
        {
            allocation[i] = chosenBlock;
            blockUsed[chosenBlock] = true;
        }
    }
}
