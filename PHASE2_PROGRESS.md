# KernelCraft — Phase 2 Progress (Part 1)

## Completed in this update

### 1. Replaced variable-length arrays in core algorithms

The following modules now use standard C++ `std::vector` for arrays whose sizes are decided at runtime:

- `Scheduling/SJF.cpp` — completed-process tracking.
- `Scheduling/PriorityScheduler.cpp` — completed-process tracking.
- `Scheduling/RoundRobin.cpp` — remaining burst times, arrival tracking, completion/waiting/turnaround times, and execution history.
- `Memory/FIFO.cpp` — page frames.
- `Memory/LRU.cpp` — page frames and recent-use tracking.
- `Memory/Optimal.cpp` — page frames.
- `Deadlock/Graph.h` and `Deadlock/Graph.cpp` — DFS visited and recursion-stack tracking.

### 2. Removed the Round Robin 100-step history limit

Previously, the Gantt-chart history used fixed arrays of length 100. A long schedule could write beyond those arrays. The history now grows with `std::vector<ExecutionStep>`.

### 3. Added basic guards

- SJF and Priority Scheduling now handle `n <= 0` without dividing by zero.
- Round Robin checks that every process has a non-negative arrival time and positive burst time before scheduling.
- Round Robin checks that a dequeued process can be mapped back to an input process before indexing the per-process arrays.

## Verification performed

- Built the core console program successfully with standard C++17 and warnings enabled:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Process/*.cpp Scheduling/*.cpp FileSystem/*.cpp Memory/*.cpp Deadlock/*.cpp DiskScheduling/*.cpp -o kernelcraft
```

- No compiler warnings were emitted by this core build.
- Page replacement comparison test with references `1 2 3 2 4 1 5` and 3 frames returned FIFO 6 faults/1 hit, LRU 6 faults/1 hit, and Optimal 5 faults/2 hits.
- Deadlock test with edges `0 -> 1`, `1 -> 2`, `2 -> 0` reported a cycle.
- Deadlock test with edges `0 -> 1`, `1 -> 2` reported no cycle.
- Round Robin test with P1 `(arrival=0, burst=5)`, P2 `(arrival=1, burst=3)`, and quantum 2 completed with average waiting time 3 and average turnaround time 7.

## Still remaining

This is a partial Phase 2 update, not a claim that all correctness and safety tasks are complete. Remaining items include:

- Validate duplicate process IDs and process input across all scheduling algorithms.
- Review FCFS arrival-time ordering and tie handling.
- Validate numeric input and stream failures throughout the menus.
- Review disk-scheduling boundaries, fixed-size arrays and request ranges.
- Review file-system deletion/cleanup and duplicate-name behavior.
- Review graph/memory-allocation bounds and edge cases.
- Inspect `Bridge/bridge_server.cpp` separately; it contains variable-length arrays but is not part of the core console build command above.
- Add repeatable tests and update the main README/build instructions.
