# KernelCraft — Phase 2, Part 2 Progress

## Completed: process ID and scheduling-input validation

### Changes made
- `ProcessManager::insertProcess` now returns `bool` to indicate whether insertion succeeded.
- Process management rejects negative PIDs and duplicate PIDs.
- CPU scheduling input rejects duplicate/negative PIDs, negative arrival times, non-positive burst times, and negative priorities.
- Invalid CPU scheduling input frees the allocated process array and returns to the main menu rather than running algorithms with invalid data.
- Existing callers that do not need the insertion result can still call `insertProcess`; the bridge's existing call remains compatible.

### Why this matters
Round Robin locates the process whose time slice finished by searching for its PID. If two processes share the same PID, it can update the remaining time for the wrong process. Unique IDs prevent this ambiguity. Arrival time must not be negative, burst time must be positive, and the current implementation treats a smaller non-negative priority number as higher priority.

### Validation performed
- Built the core application using `g++ -std=c++17 -Wall -Wextra -Wpedantic`.
- Ran `tests/PIDValidationTest.cpp`: first PID accepted, duplicate PID rejected, unique PID accepted, negative PID rejected.
- Ran a menu-level input test with two processes using the same PID; the program rejected the input and returned to the main menu.

### Current limitations
- These checks validate numeric ranges but do not yet recover from non-numeric terminal input (for example, typing `abc` where an integer is expected). Input-stream recovery remains a separate hardening task.
- This does not yet fix FCFS arrival-time ordering, disk-scheduling edge cases, or file-system cleanup. Those remain on the Phase 2 checklist.

## Suggested next task
Review FCFS ordering and validate disk scheduling request counts/positions and SCAN/C-SCAN boundary handling.
