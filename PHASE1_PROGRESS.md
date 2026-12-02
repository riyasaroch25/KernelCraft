# KernelCraft — Phase 1 Progress

This update connects the existing page-replacement and deadlock modules to the main menu and implements memory allocation.

## Changes made

1. **Page replacement menu integration**
   - Connected FIFO, LRU, and Optimal to their existing classes.
   - Connected `Compare All` to `PageReplacementComparison`.
   - The algorithms display each page reference, the frame contents, page faults, and page hits.

2. **Deadlock detection menu integration**
   - Connected the edge list entered in the menu to `DeadlockDetector::run()`.
   - The graph is displayed and DFS cycle detection reports either `Deadlock detected.` or `No deadlock detected.`
   - Enter vertices using zero-based IDs: for 3 vertices, valid IDs are 0, 1, and 2.

3. **Memory allocation implementation**
   - Added `Memory/MemoryAllocation.h` and `Memory/MemoryAllocation.cpp`.
   - Implemented First Fit, Best Fit, and Worst Fit.
   - Each block can be allocated to at most one process in a run. A process that cannot fit is reported as `Not allocated`.
   - Added positive-size validation for block sizes and process requirements in the menu.

## Build and test

Build the core console program from the project root with a C++ compiler that supports the current GNU C++ extensions:

```bash
g++ -std=gnu++17 -Wall -Wextra -Wpedantic main.cpp Process/*.cpp Scheduling/*.cpp FileSystem/*.cpp Memory/*.cpp Deadlock/*.cpp DiskScheduling/*.cpp -o kernelcraft
```

The build completed successfully in this update. Manual runs checked:
- Page replacement comparison using page references `1 2 3 2 4 1 5` and 3 frames: FIFO 6 faults/1 hit, LRU 6 faults/1 hit, Optimal 5 faults/2 hits.
- Deadlock graph with edges `0 -> 1`, `1 -> 2`, `2 -> 0`: cycle detected.
- Deadlock graph with edges `0 -> 1`, `1 -> 2`: no cycle detected.
- First Fit, Best Fit, and Worst Fit using blocks `100 500 200 300 600` and processes `212 417 112 426`.

## Known work still remaining

The build reports warnings about variable-length arrays in existing scheduling, page-replacement, and graph code. GNU C++ accepts these as extensions, but standard C++ portability work remains. Other tasks from the project tracker—input handling across all menus, edge-case fixes, broader tests, filesystem cleanup, README/build cleanup—are not claimed as complete by this update.
