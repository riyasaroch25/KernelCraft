# KernelCraft Project Completion Report

## Work completed in this package

### Phase 1 — Feature integration
- Connected FIFO, LRU, Optimal and page-replacement comparison to the console menu.
- Connected the deadlock graph input to the detector.
- Added First Fit, Best Fit and Worst Fit memory allocation and menu choices.

### Phase 2 — Correctness and safety improvements
- Replaced variable-length arrays in the reviewed algorithms with standard C++ containers.
- Replaced Round Robin's fixed-size execution history with a vector.
- Added validation for duplicate/negative process IDs and invalid scheduling values.
- Updated FCFS to schedule by arrival time while preserving input order for equal arrival times.
- Improved disk scheduling request validation and replaced fixed-size SSTF tracking storage.
- Corrected simulated file-system cleanup and made names globally unique to keep name-based search/deletion deterministic.
- Converted the graph adjacency matrix to `std::vector<std::vector<int>>` to simplify ownership and avoid manual matrix allocation/deallocation.

### Phase 3 — Tests performed
- CMake configure/build with C++17 and `-Wall -Wextra -Wpedantic`: passed in the development environment.
- Process manager PID regression test: passed.
- File-system create/search/duplicate-name/delete-descendant regression test: passed.
- Memory allocation smoke tests for First Fit, Best Fit and Worst Fit: passed.
- Disk scheduling regression tests: passed (including FCFS 640, SSTF 236, SCAN 331, C-SCAN 382 for the supplied classic request set).
- Console startup/exit smoke test: passed.

Run all included standalone regression tests using `bash tests/run_tests.sh` (Linux/macOS/WSL) or `tests\run_tests_windows.bat` (Windows with g++).

## Important limitations that remain

- This project is an educational simulator, not a real operating system.
- Some legacy console input paths expect numeric input and do not yet recover gracefully from every non-numeric entry.
- Deadlock detection is directed-cycle detection on a simplified graph, not a complete OS resource-allocation model.
- The file-system simulation uses globally unique names and does not support full path-based operations or persistence to disk.
- The optional Bridge/frontend is included as project material but is not part of the primary CMake console target and should be tested separately before demonstrating it.
- Testing is focused regression/smoke testing, not exhaustive proof of every edge case.

## Definition of done status

- Core advertised console modules are integrated: yes.
- Standard C++17 console build: yes.
- Focused regression tests and build instructions: yes.
- README, CMake build and helper run scripts: yes.
- All possible invalid-input cases, all textbook algorithm variants, and optional frontend/bridge end-to-end integration exhaustively tested: no; see limitations above.
