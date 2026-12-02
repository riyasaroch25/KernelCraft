# KernelCraft — Phase 2, Part 3: FCFS Arrival-Time Ordering

## Change made

Updated `Scheduling/FCFS.cpp` so First-Come, First-Served scheduling processes are ordered by arrival time instead of blindly following the order in which the user entered them. `std::stable_sort` is used so processes with the same arrival time retain their original input order.

Also added a guard for an empty/null process list and rejects negative arrival times or non-positive burst times before scheduling. Average waiting and turnaround times are calculated only after the process list has been validated.

## Verification performed

- Compiled the core console application using C++17 with `-Wall -Wextra -Wpedantic` successfully.
- Compiled and ran `fcfs_test.cpp` with processes deliberately entered out of arrival order.
- Observed execution order: P1 (arrival 0), P2 (arrival 0), P3 (arrival 4).
- Observed average waiting time: 1.33333; average turnaround time: 3.33333.

## Explain it to your teacher

"I fixed FCFS so it schedules processes based on arrival time, not the order in which they are entered. I used `std::stable_sort`, which sorts by arrival time and preserves the original order for processes arriving at the same time. I also added checks for empty input, negative arrival time, and zero or negative burst time. I tested it with an input list that was intentionally out of order."

## Remaining work

This is a focused FCFS fix, not a complete correctness audit. Next, review disk scheduling: validate request count and track positions, inspect SCAN/C-SCAN behavior at disk boundaries, and test requests on both sides of the initial head position.
