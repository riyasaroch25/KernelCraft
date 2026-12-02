#include "../Memory/MemoryAllocation.h"
// Smoke test: each strategy should handle a normal allocation request without crashing.
int main()
{
    const int blocks[] = {100, 500, 200, 300, 600};
    const int processes[] = {212, 417, 112, 426};
    MemoryAllocation allocator;
    allocator.firstFit(blocks, 5, processes, 4);
    allocator.bestFit(blocks, 5, processes, 4);
    allocator.worstFit(blocks, 5, processes, 4);
    return 0;
}
