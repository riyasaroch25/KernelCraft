# KernelCraft — Data-Structure-Driven Operating System Simulator

KernelCraft is an educational, menu-driven C++ console project that demonstrates core operating-system concepts through small simulations. It is **not a real operating system** and does not manage the computer's actual processes, memory, disks, or files.

## Features

- **Process management:** custom linked-list storage with insert, delete, search, display, and status update.
- **CPU scheduling:** FCFS, non-preemptive SJF, non-preemptive Priority, and Round Robin; includes comparison of scheduling metrics.
- **Memory allocation:** First Fit, Best Fit, and Worst Fit.
- **Page replacement:** FIFO, LRU, and Optimal, with a comparison option.
- **Deadlock demonstration:** directed graph input and DFS cycle detection. This is a simplified cycle model, not a complete resource-allocation-graph deadlock proof.
- **Simulated file system:** directory/file tree using first-child/next-sibling pointers; create, search, delete, and display.
- **Disk scheduling:** FCFS, SSTF, SCAN, and C-SCAN with total head movement and comparison.
- **Custom data structures:** linked-list queues, circular queue, priority queue, stack, and process list.
- **Data persistence:** manually save, load, view, and clear each module's data in plain-text `.kcd` files that survive restarts (see [Data persistence](#data-persistence)).
- **Optional bridge/frontend files:** a small bridge server and browser UI are included, but the primary supported run path is the console application below.

See [`PROJECT_COMPLETION_REPORT.md`](PROJECT_COMPLETION_REPORT.md) for implemented changes, tests performed, and remaining limitations.

## Requirements

- A C++17 compiler (GCC, Clang, or a recent MinGW-w64 g++ on Windows).
- Optional: CMake 3.16 or newer.
- VS Code is recommended but not required.

## Build and run (Windows — VS Code)

1. Extract the ZIP to a normal folder, for example `C:\Users\YourName\Documents\KernelCraft`.
2. Open that folder in VS Code (`File → Open Folder`).
3. Open `Terminal → New Terminal`.
4. Check that a C++ compiler is installed:

   ```powershell
   g++ --version
   ```

5. If the command is not recognized, install a MinGW-w64 toolchain and add its `bin` folder to the Windows `PATH`, then restart VS Code.
6. Compile the console application from the project root:

   ```powershell
   g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Process\Process.cpp Scheduling\*.cpp Stack\Stack.cpp FileSystem\*.cpp Memory\*.cpp Deadlock\*.cpp DiskScheduling\*.cpp Persistence\*.cpp -o KernelCraft.exe
   ```

7. Run it:

   ```powershell
   .\KernelCraft.exe
   ```

Use the numbered menu to select a module. Choose the module's **Back to Main Menu** option to return. Choose **8** for Data Persistence and **9** to exit; if any module has unsaved changes, KernelCraft offers to save them first.

## Build and run (Linux / macOS / WSL)

From the project root:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Process/Process.cpp Scheduling/*.cpp Stack/Stack.cpp FileSystem/*.cpp Memory/*.cpp Deadlock/*.cpp DiskScheduling/*.cpp Persistence/*.cpp -o KernelCraft
./KernelCraft
```

## Build with CMake

```bash
cmake -S . -B build
cmake --build build --config Release
```

Run `build/KernelCraft` on Linux/macOS or `build\Release\KernelCraft.exe` on a typical Windows multi-configuration generator. With a single-configuration MinGW generator, the executable may be directly in `build`.

## Quick sample inputs

### FCFS scheduling
Choose `2` (CPU Scheduling), enter `3` processes:

| PID | Name | Arrival | Burst | Priority |
|---:|---|---:|---:|---:|
| 3 | P3 | 4 | 1 | 2 |
| 1 | P1 | 0 | 3 | 1 |
| 2 | P2 | 0 | 2 | 3 |

Then choose `1` (FCFS). Processes should be scheduled by arrival time; for equal arrivals, original entry order is preserved.

### Page replacement
Choose `4`, enter reference count `7`, page references `1 2 3 1 4 2 5`, frames `3`, then select FIFO/LRU/Optimal or Compare All.

### Deadlock cycle check
Choose `5`, enter vertices `3`, edges `3`, then edges `0 1`, `1 2`, `2 0`. The directed cycle should be detected. Repeat with `0 1`, `1 2` to test a graph with no cycle.

### File system
Choose `6`, create a directory called `docs` under `Root`, create a file called `notes.txt` under `docs`, and display the tree. Names are globally unique in this simplified simulator and must not contain spaces or path separators.

## Testing

The `tests/` directory contains focused regression tests. Run `bash tests/run_tests.sh` on Linux/macOS/WSL or `tests\run_tests_windows.bat` on Windows. `tests/PersistenceTest.cpp` covers saving, loading, damaged files, clearing, and export/import against a scratch storage folder. Build the test programs separately (they each have their own `main`) rather than compiling every `.cpp` file into the main executable.

Example for disk scheduling regression test:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/DiskSchedulingTest.cpp DiskScheduling/DiskScheduler.cpp -o disk_test
./disk_test
```

Example for PID validation test (review its includes before compiling if the source structure changes):

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/PIDValidationTest.cpp Process/Process.cpp -o pid_test
./pid_test
```

## Known limitations

- This is a teaching simulator; it does not perform real OS operations.
- The deadlock module detects directed cycles in a simplified graph and does not model all operating-system resource-allocation semantics.
- The simulated file system uses globally unique names to keep name-only search/delete operations unambiguous; it is not a full path-based file system.
- Scheduling algorithms are educational implementations and should be checked against the assumptions shown in their menu and code before using them as reference implementations for every OS textbook variant.
- Most menu prompts expect numeric input. Menu choices now recover from non-numeric text, but some data-entry prompts still need more comprehensive recovery; enter the requested data type at each prompt.


## Data persistence

KernelCraft can save the data you enter and restore it after the program (or browser tab) is closed. Saving and loading are always manual: nothing is written, loaded, or deleted unless you choose it.

### Active data vs saved data

- **Active data** is what the program is working with right now. In the console app, each module keeps its data for the whole run, so reopening a module offers **Use current data** or **Enter new data**. Active data is lost when the program exits.
- **Saved data** is a copy written to disk (console) or to browser storage (frontend). It stays until you overwrite or clear it.

### Console app: Data Persistence menu (main menu option 8)

The menu first lists every module with its active data, any unsaved changes, and the saved copy with its date and time. Then:

| Option | What it does |
|---|---|
| 1. Save data | Save one module, or all modules that have active data. Asks before overwriting an existing saved copy. |
| 2. Load data | Load one module or all saved modules. Asks before replacing active data. Loading replaces the module's data, so it never creates duplicate processes or file-system entries. |
| 3. View saved data | Print the saved records of one or all modules as tables, without loading them. |
| 4. Clear saved data | Delete the saved file of one module (asks y/n) or of all modules (type `CLEAR`). Active data is never touched. |
| 5. Export saved data to one file | Write every valid saved module into one `.kcd` file, for example to move it to the browser. |
| 6. Import a .kcd data file | Read a `.kcd` file (for example one exported from the browser) and store its modules as saved data. Asks before overwriting; use Load afterwards to make them active. |

Modules covered: Process Management, CPU Scheduling, Memory Management, Page Replacement, Deadlock Detection, File System, and Disk Scheduling. The algorithm you last ran in a module (and the Round Robin time quantum) is saved with its inputs. Memory allocation results are saved too, and recomputed on load so they always match the restored inputs.

When you choose **Exit** with unsaved changes, KernelCraft lists the changed modules and offers **Save these modules and exit**, **Exit without saving**, or **Cancel**.

### Browser frontend: Data Persistence page

Open **Data Persistence** in the left navigation (or from the dashboard). The modules table shows each module's active data (tagged **Unsaved changes** when it differs from the saved copy), its saved data, and when it was saved. Each module has **Save**, **Load**, **View**, and **Clear**, and **Save all** / **Load all** sit at the top. Overwriting, replacing active data, and clearing ask for confirmation in a dialog; **Clear all saved data** also requires typing `CLEAR`. **Export saved data** downloads a `.kcd` file and **Import .kcd file** reads one. The page warns before the tab is closed or reloaded while any module has unsaved changes.

In the browser, a module has active data once you have entered or run something in it (for example after **Run simulation**). The example values pre-filled in the forms are not treated as data until you run them.

### Storage architecture

```text
Persistence/
├── SessionData.h / .cpp         # KernelSession: every module's active data for the run,
│                                # snapshots, validation, applying a snapshot to the live structures
└── PersistenceManager.h / .cpp  # .kcd format, file I/O, saveData / loadData / viewSavedData /
                                 # clearSavedData / saveAllData / loadAllData, export and import
storage/                         # created on first save (console app)
├── process.kcd  cpu.kcd  memory.kcd  paging.kcd
└── deadlock.kcd  filesystem.kcd  disk.kcd
frontend/persistence.js          # the same format and operations for the browser
```

- **Console storage location:** the `storage/` folder in the directory you run KernelCraft from (the project root when you use `run_windows.bat` or `run_unix.sh`). Set the `KERNELCRAFT_STORAGE` environment variable to use another folder. Paths work on Windows and Linux.
- **Browser storage location:** this browser's local storage for the page, under keys `kernelcraft-data:<module>`. Each value is the same text as the matching `.kcd` file.
- **Safe writes:** the console writes a temporary file and swaps it in only after the write succeeds, so a failed save never destroys the previous saved copy.
- **Validation:** data is checked before saving and when loading. A missing, truncated, or otherwise damaged file is reported with the file name, line number, and reason, and active data is left unchanged.

### File format (`.kcd`)

Plain text, one record per line, readable in any editor. A file starts with a version header and holds one or more module sections:

```text
KERNELCRAFT_DATA 1
MODULE cpu
SAVED 2026-11-01T23:39:39
ALGORITHM RR
QUANTUM 2
PROCESS 1 init 0 5 2 Ready
PROCESS 2 shell 1 3 1 Ready
END
MODULE filesystem
SAVED 2026-11-01T23:39:39
NODE DIR docs Root
NODE FILE notes.txt Root/docs
END
```

| Module | Records |
|---|---|
| `process` | `PROCESS pid name arrival burst priority status` |
| `cpu` | `ALGORITHM NONE/FCFS/SJF/PRIORITY/RR`, `QUANTUM n` (0 unless RR), `PROCESS ...` |
| `memory` | `ALGORITHM NONE/FIRST_FIT/BEST_FIT/WORST_FIT`, `BLOCKS count sizes...`, `PROCESSES count sizes...`, optional `ALLOCATION count blocks...` (1-based block, 0 = not allocated) |
| `paging` | `ALGORITHM NONE/FIFO/LRU/OPTIMAL`, `FRAMES n`, `REFERENCES count pages...` |
| `deadlock` | `VERTICES n`, `EDGE source destination` |
| `filesystem` | `NODE DIR/FILE name parentPath`, parents listed before their children |
| `disk` | `ALGORITHM NONE/FCFS/SSTF/SCAN/C-SCAN`, `HEAD n`, `SIZE n`, `DIRECTION 0/1`, `REQUESTS count tracks...` |

Text fields are single tokens: `%`, spaces and control characters are written as `%XX` (for example `my%20app`). The console's per-module files and the browser's export use this one format, so you can export from one and import into the other.

### Persistence limitations

- The console and the browser have different input rules. A file with names containing spaces, duplicate file-system names in different folders, or decimal times (all allowed in the browser) is refused by the console with a message naming the problem value.
- Memory allocation differs: the console places one process per block, while the browser lets several processes share a block. Allocation is recomputed with the loading side's rules, so the same inputs can show a different allocation in each.
- The browser always sweeps right first for SCAN/C-SCAN. A console file saved with direction left loads with a note that the sweep direction changed.
- In the browser, Process Management and CPU Scheduling share one process list, so loading either replaces the list for both.
- Stack contents are not persisted.
- Browser storage belongs to one browser profile and can be cleared by the browser (for example when clearing site data, or in private browsing). Export a `.kcd` file to keep a copy elsewhere.
- Browsers only show the "leave page?" warning after you have clicked or typed in the page.

## Run the browser frontend (Windows)

The project includes an interactive browser dashboard in `frontend/`. The dashboard's current simulators run in JavaScript in your browser; they do not call the C++ executable or the optional bridge. This makes the frontend easy to launch, but its results are a browser-side educational simulation rather than results returned by the C++ modules.

1. Extract the project ZIP.
2. Open the `KernelCraft` folder.
3. Double-click `run_frontend_windows.bat` (or open `frontend/index.html` in a browser).
4. Use the left navigation to open Process Management, CPU Scheduling, Memory Management, Page Replacement, Deadlock Detection, File System, Disk Scheduling, Stack, and Data Persistence.

No npm packages or Python packages are required for the browser frontend. Icons are bundled in `frontend/icons.js`, so it works offline; with an internet connection it also loads the Instrument Serif, Inter and JetBrains Mono fonts from Google Fonts (offline it falls back to system fonts). Module data is kept in the current browser tab and resets when the page is reloaded unless you save it on the Data Persistence page.

The interface follows the **Vinyl Noir** design system: warm charcoal surfaces, serif display headings, and a single amber accent reserved for whatever is "now playing" — the active page, the current step of a playback, or the best result in a comparison. A switch in the top bar toggles between the dark theme and a light one derived from the same tokens; the choice is remembered in the browser.

### Frontend features
- Add/delete processes with input validation and duplicate-PID protection.
- FCFS, non-preemptive SJF, non-preemptive Priority, and Round Robin CPU scheduling with Gantt-style timeline and waiting/turnaround metrics.
- First Fit, Best Fit, and Worst Fit memory allocation.
- FIFO, LRU, and Optimal page replacement with hit/fault counts and frame snapshots.
- Directed-cycle detection using DFS (a simplified deadlock model), with the cycle path and a graph drawing.
- Tree-style file/folder simulation with duplicate sibling-name protection.
- FCFS, SSTF, SCAN, and C-SCAN disk scheduling with total head movement and a seek chart (SCAN and C-SCAN sweep toward the high end first, matching `DiskScheduler.cpp`).
- Push/pop stack visualization.
- Step-through playback (play, pause, scrub) for CPU scheduling, page replacement and disk scheduling.
- Side-by-side comparison of all four CPU scheduling algorithms on the same process list.
- Data Persistence page: save, load, view, and clear module data in browser storage, and export/import `.kcd` files shared with the console app.

## Project structure

```text
KernelCraft/
├── main.cpp
├── Process/          # Process structure and linked-list manager
├── Scheduling/       # FCFS, SJF, Priority, Round Robin, queues
├── Stack/            # Stack implementation
├── Memory/           # Allocation and page replacement
├── Deadlock/         # Graph and cycle detection
├── FileSystem/       # Simulated file/directory tree
├── DiskScheduling/   # Disk scheduling algorithms
├── Persistence/      # Save/load manager and session data (see Data persistence)
├── storage/          # Saved .kcd files, created on first save (git-ignored)
├── Bridge/            # Optional bridge/server code
├── frontend/          # Optional browser UI files
└── tests/             # Standalone regression tests
```

## Suggested presentation summary

“KernelCraft is a menu-driven C++ operating-system concept simulator. It demonstrates how data structures support OS algorithms: a linked list manages process records, queues support scheduling, page-replacement algorithms model frame selection, graph DFS detects cycles, a tree represents files and folders, and disk algorithms compare head movement. I implemented menu integration, added input checks and regression tests, and documented how to build and run the project.”
