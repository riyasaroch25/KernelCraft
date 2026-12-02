# KernelCraft — Completed and Remaining Work

This file tracks what is finished and what is still open. For earlier phases (menu integration, correctness fixes, original regression tests), see [`PROJECT_COMPLETION_REPORT.md`](PROJECT_COMPLETION_REPORT.md).

## Completed

### Console simulator (earlier phases)
- Process management (linked list), CPU scheduling (FCFS, SJF, Priority, Round Robin, comparison), memory allocation (First/Best/Worst Fit), page replacement (FIFO, LRU, Optimal, comparison), deadlock cycle detection (DFS), simulated file system (tree), and disk scheduling (FCFS, SSTF, SCAN, C-SCAN, comparison).
- Input validation, regression tests for PID handling, file system, memory allocation, and disk scheduling.

### Browser frontend
- Rebuilt in the Vinyl Noir design system, with light/dark theme switch, step-through playback, charts, and inline validation messages.
- Browser C-SCAN now serves the wrapped requests in ascending order, matching `DiskScheduler.cpp`.

### Persistent data management (manual save and load)

**Console app**
- Added `Persistence/SessionData.{h,cpp}`: a `KernelSession` that keeps every module's active data for the whole run, plus snapshots, validation, and safe restoring into the real data structures (the `ProcessManager` linked list and the `FileSystem` tree).
- Added `Persistence/PersistenceManager.{h,cpp}` with `saveData`, `loadData`, `viewSavedData`, `clearSavedData`, `saveAllData`, `loadAllData`, plus export to one file and import from a file.
- One plain-text `.kcd` file per module in `storage/` (or `$KERNELCRAFT_STORAGE`), written with standard `fstream`. Each save goes to a temporary file that is swapped in only after it succeeds.
- Main menu option **8. Data Persistence**: save, load, view, clear (one or all modules), export, and import. Every overwrite, replace, and clear asks first; clearing all requires typing `CLEAR`.
- Module menus reuse active data ("Use current data" / "Enter new data"). CPU Scheduling can also copy the process list from Process Management.
- Exit warns about unsaved changes and offers to save them.
- Menu choices now recover from non-numeric input and from the end of input, instead of looping forever.
- Small additions to existing classes: `ProcessManager::getHead/count/clear`, `FileSystem::getRoot/isEmpty/clear`, and `MemoryAllocation::computeAllocation` (the existing printed output is unchanged).

**Browser frontend**
- New **Data Persistence** page (`frontend/persistence.js`): per-module and all-module save, load, view, and clear in browser storage, using the same `.kcd` format as the console.
- Shows active and saved data side by side, with an **Unsaved changes** tag, the last-saved time, confirmation dialogs, empty states, a loading indicator for imports, and a warning before closing the tab with unsaved changes.
- Export and import of `.kcd` files, so data moves between the browser and the console app.

### Tests run for persistence
| Scenario | Console | Browser |
|---|---|---|
| 1–4. Enter data, save, restart, load, values match | Passed (4 scripted runs of `KernelCraft.exe`) | Passed (reload; restored data identical to the original) |
| 5. Save modules independently | Passed | Passed |
| 6. Save all modules | Passed | Passed |
| 7. Load only one module | Passed | Passed |
| 8. Load all modules | Passed | Passed |
| 9. Load when no saved file exists | Passed | Passed |
| 10. Corrupted / truncated / invalid file | Passed (others still load; active data unchanged) | Passed |
| 11. Clear one module | Passed | Passed |
| 12. Clear all modules | Passed (`CLEAR` required) | Passed (`CLEAR` required) |
| 13. Clearing does not affect active data | Passed | Passed |
| 14. Existing functionality still works | Passed (4 original tests; old and new builds print identical algorithm output for the same session) | Passed (all modules run) |
| Cross-app exchange | Browser export imported into the console and used | Console export imported into the browser and used |

`tests/PersistenceTest.cpp` automates the console-side checks; it is part of `tests/run_tests.sh` and `tests/run_tests_windows.bat`.

## Remaining work

- **Different rules in browser and console.** The browser allows names with spaces, duplicate file names in different folders, and decimal times; the console rejects files containing them (with a clear message). Aligning the two input rules would make every file portable.
- **Different memory allocation semantics.** Console: one process per block. Browser: several processes can share a block. The same inputs can therefore show different allocations.
- **Disk direction.** The browser only simulates the right-first sweep, so a console file saved with direction left loads with a note.
- **Shared process list in the browser.** Process Management and CPU Scheduling use one list there, so loading either one replaces both.
- **Stack** contents are not persisted (not in the module list for this feature).
- **CMake build** was not run in this environment (CMake is not installed here); `CMakeLists.txt` lists the new sources, and the g++ build and test scripts were run.
- **Linux/macOS run** of the new code was not executed here (only Windows with MinGW g++ 6.3). The code uses only portable C++ and POSIX/Windows-guarded directory creation.
- **Data-entry prompts** inside module menus still assume numeric input where a number is asked for; only menu choices were hardened.
- The optional bridge (`server.py`, `Bridge/`) is unchanged and does not use the persistence layer.
