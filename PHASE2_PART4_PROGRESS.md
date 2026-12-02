# KernelCraft — Phase 2, Part 4: Disk Scheduling Safety and Boundary Fixes

## Changes made

- Replaced fixed-size arrays used internally by SSTF, SCAN and C-SCAN with `std::vector`, removing the hidden 100-request limit in those algorithms.
- Added input validation to disk algorithms for null/empty request arrays, invalid head positions, invalid disk sizes, invalid directions and request positions outside the disk range.
- Updated the disk menu to limit request counts to 1–10000, check whether each request can be read as an integer, validate disk size/head position, and reject requests outside `0` to `diskSize - 1`.
- Updated SCAN and C-SCAN so requests exactly at the initial head position are included in the service sequence. Disk boundaries are handled explicitly.
- Added `tests/DiskSchedulingTest.cpp` with known FCFS, SSTF, SCAN and C-SCAN examples plus an edge case involving the head and disk boundaries.

## Verification performed

- Built the main console application using `g++ -std=c++17 -Wall -Wextra -Wpedantic` successfully.
- Compiled and ran `tests/DiskSchedulingTest.cpp` successfully.
- Example request list `{98, 183, 37, 122, 14, 124, 65, 67}`, initial head `53`, disk size `200`, direction right produced:
  - FCFS: 640 tracks
  - SSTF: 236 tracks
  - SCAN: 331 tracks
  - C-SCAN: 382 tracks
- Edge test with requests `{0, 53, 199}` and head `53` confirmed SCAN includes a request equal to the head and handles the upper boundary.

## Explain it to your teacher

"I improved the disk scheduling modules by removing fixed-size internal arrays and using `std::vector`, so the algorithms are no longer restricted to 100 requests. I added validation for disk size, head position, direction, and each request's valid range. I also corrected SCAN and C-SCAN to include requests that are exactly at the starting head position and tested all four algorithms against a known example and a boundary case. The core project compiles under C++17 with warning flags."

## Known remaining work

This does not finish the entire Phase 2 review. Remaining tasks include file-system ownership/cleanup and duplicate-name behavior, robust numeric input handling across every menu, edge cases in other scheduling algorithms, broader end-to-end tests, and README/build documentation. `DiskResult` currently uses an `int` movement total, so extremely large theoretical inputs could still overflow even though the menu limits request count.
