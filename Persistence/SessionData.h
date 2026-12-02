#ifndef SESSION_DATA_H
#define SESSION_DATA_H

#include <string>
#include <vector>

#include "../Process/Process.h"
#include "../FileSystem/FileSystem.h"

// Modules whose active data can be saved and loaded.
enum DataModule
{
    MODULE_PROCESS,
    MODULE_CPU,
    MODULE_MEMORY,
    MODULE_PAGING,
    MODULE_DEADLOCK,
    MODULE_FILESYSTEM,
    MODULE_DISK,
    MODULE_COUNT
};

// Key used in storage file names and in the MODULE line of a data file.
const char* moduleKey(DataModule module);
// Human-readable module name for menus.
const char* moduleTitle(DataModule module);
// Returns MODULE_COUNT when the key is unknown.
DataModule moduleFromKey(const std::string& key);

// Algorithm fields hold "NONE" until the user runs an algorithm.
struct CpuData
{
    std::vector<Process> processes;
    std::string algorithm = "NONE";   // NONE, FCFS, SJF, PRIORITY, RR
    int quantum = 0;                  // used by RR; 0 when not set
};

struct MemoryData
{
    std::vector<int> blocks;
    std::vector<int> processes;
    std::string algorithm = "NONE";   // NONE, FIRST_FIT, BEST_FIT, WORST_FIT
    std::vector<int> allocation;      // 1-based block per process, 0 = not allocated
};

struct PageReplacementData
{
    std::vector<int> references;
    int frames = 0;
    std::string algorithm = "NONE";   // NONE, FIFO, LRU, OPTIMAL
};

struct DeadlockEdge
{
    int source;
    int destination;
};

struct DeadlockData
{
    int vertices = 0;
    std::vector<DeadlockEdge> edges;
};

struct DiskData
{
    std::vector<int> requests;
    int head = 0;
    int diskSize = 0;
    int direction = 1;                // 0 = left, 1 = right
    std::string algorithm = "NONE";   // NONE, FCFS, SSTF, SCAN, C-SCAN
};

// One file-system entry in pre-order, so every parent precedes its children.
struct FileRecord
{
    bool isDirectory;
    std::string name;
    std::string parentPath;           // "Root" or "Root/docs/..."
};

// Everything the user has entered during this run of the program.
class KernelSession
{
public:
    ProcessManager processes;
    CpuData cpu;
    MemoryData memory;
    PageReplacementData paging;
    DeadlockData deadlock;
    FileSystem fileSystem;
    DiskData disk;

    // True when a module's active data changed since it was last saved or loaded.
    bool modified[MODULE_COUNT] = {false, false, false, false, false, false, false};

    bool hasData(DataModule module) const;
    // One-line description of the active data, e.g. "3 processes".
    std::string describe(DataModule module) const;
    bool hasUnsavedChanges() const;
};

// Walks the file-system tree in pre-order.
std::vector<FileRecord> collectFileRecords(const FileSystem& fileSystem);

// A copy of one module's data, detached from the live data structures.
// Only the fields that belong to `module` are used.
struct ModuleSnapshot
{
    DataModule module = MODULE_COUNT;
    std::string savedAt;              // local time, "YYYY-MM-DDTHH:MM:SS"
    std::vector<Process> processes;   // MODULE_PROCESS
    CpuData cpu;
    MemoryData memory;
    PageReplacementData paging;
    DeadlockData deadlock;
    std::vector<FileRecord> files;    // MODULE_FILESYSTEM
    DiskData disk;
};

ModuleSnapshot captureSnapshot(DataModule module, const KernelSession& session);
std::string describeSnapshot(const ModuleSnapshot& snapshot);

// Checks every rule the console menus enforce. On failure, error explains why.
bool validateSnapshot(const ModuleSnapshot& snapshot, std::string& error);

// Replaces the module's active data with the snapshot. The snapshot is validated
// first, so active data is untouched when this returns false.
bool applySnapshot(const ModuleSnapshot& snapshot, KernelSession& session, std::string& error);

#endif
