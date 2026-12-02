#ifndef MEMORY_ALLOCATION_H
#define MEMORY_ALLOCATION_H

class MemoryAllocation
{
public:
    void firstFit(const int blocks[], int blockCount,
                  const int processes[], int processCount);
    void bestFit(const int blocks[], int blockCount,
                 const int processes[], int processCount);
    void worstFit(const int blocks[], int blockCount,
                  const int processes[], int processCount);

    // Fills allocation[i] with the 0-based block chosen for process i, or -1.
    // strategy: 1 = First Fit, 2 = Best Fit, 3 = Worst Fit. Prints nothing.
    static void computeAllocation(const int blocks[], int blockCount,
                                  const int processes[], int processCount,
                                  int strategy, int allocation[]);

private:
    void allocate(const int blocks[], int blockCount,
                  const int processes[], int processCount,
                  int strategy, const char* strategyName);
};

#endif
