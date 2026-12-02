#include "SessionData.h"

#include <cctype>
#include <set>
#include <sstream>

#include "../FileSystem/FileNode.h"
#include "../Memory/MemoryAllocation.h"

using namespace std;

namespace
{
const char* MODULE_KEYS[MODULE_COUNT] = {"process", "cpu", "memory", "paging", "deadlock", "filesystem", "disk"};
const char* MODULE_TITLES[MODULE_COUNT] = {"Process Management", "CPU Scheduling", "Memory Management", "Page Replacement", "Deadlock Detection", "File System", "Disk Scheduling"};

bool oneOf(const string& value, const char* const options[], int count)
{
    for (int i = 0; i < count; i++)
        if (value == options[i]) return true;
    return false;
}

const char* const CPU_ALGORITHMS[] = {"NONE", "FCFS", "SJF", "PRIORITY", "RR"};
const char* const MEMORY_ALGORITHMS[] = {"NONE", "FIRST_FIT", "BEST_FIT", "WORST_FIT"};
const char* const PAGING_ALGORITHMS[] = {"NONE", "FIFO", "LRU", "OPTIMAL"};
const char* const DISK_ALGORITHMS[] = {"NONE", "FCFS", "SSTF", "SCAN", "C-SCAN"};

// Same rules as FileSystem's own name check, plus the reserved Root name.
bool validEntryName(const string& name)
{
    if (name.empty() || name == "." || name == ".." || name == "Root") return false;
    for (unsigned char ch : name)
        if (isspace(ch) || ch == '/' || ch == '\\') return false;
    return true;
}

bool validToken(const string& value)
{
    if (value.empty()) return false;
    for (unsigned char ch : value)
        if (isspace(ch)) return false;
    return true;
}

bool validateProcesses(const vector<Process>& processes, string& error)
{
    if (processes.empty()) { error = "it contains no processes"; return false; }
    set<int> pids;
    for (const Process& p : processes)
    {
        ostringstream where;
        where << "process P" << p.pid << ": ";
        if (p.pid < 0) { error = where.str() + "PID must be non-negative"; return false; }
        if (!pids.insert(p.pid).second) { error = where.str() + "PID appears more than once"; return false; }
        if (!validToken(p.name)) { error = where.str() + "name must be one word (the console reads names without spaces)"; return false; }
        if (p.arrivalTime < 0) { error = where.str() + "arrival time must be 0 or greater"; return false; }
        if (p.burstTime <= 0) { error = where.str() + "burst time must be greater than 0"; return false; }
        if (p.priority < 0) { error = where.str() + "priority must be 0 or greater"; return false; }
        if (!validToken(p.status)) { error = where.str() + "status must be one word"; return false; }
    }
    return true;
}

bool allPositive(const vector<int>& values)
{
    for (int v : values)
        if (v <= 0) return false;
    return true;
}

int strategyFor(const string& algorithm)
{
    if (algorithm == "FIRST_FIT") return 1;
    if (algorithm == "BEST_FIT") return 2;
    if (algorithm == "WORST_FIT") return 3;
    return 0;
}

void collectRecursive(const FileNode* node, const string& parentPath, vector<FileRecord>& records)
{
    for (const FileNode* child = node->firstChild; child != nullptr; child = child->nextSibling)
    {
        records.push_back({child->isDirectory, child->name, parentPath});
        if (child->isDirectory) collectRecursive(child, parentPath + "/" + child->name, records);
    }
}

string lastSegment(const string& path)
{
    size_t slash = path.rfind('/');
    return slash == string::npos ? path : path.substr(slash + 1);
}

// Builds the records into fileSystem. Assumes fileSystem is empty and the records are valid.
bool buildFileSystem(const vector<FileRecord>& records, FileSystem& fileSystem, string& error)
{
    for (const FileRecord& record : records)
    {
        string parent = lastSegment(record.parentPath);
        bool created = record.isDirectory ? fileSystem.createDirectory(record.name, parent)
                                          : fileSystem.createFile(record.name, parent);
        if (!created)
        {
            error = "could not create \"" + record.name + "\" in " + record.parentPath;
            return false;
        }
    }
    return true;
}
}

const char* moduleKey(DataModule module) { return module < MODULE_COUNT ? MODULE_KEYS[module] : "unknown"; }
const char* moduleTitle(DataModule module) { return module < MODULE_COUNT ? MODULE_TITLES[module] : "Unknown"; }

DataModule moduleFromKey(const string& key)
{
    for (int i = 0; i < MODULE_COUNT; i++)
        if (key == MODULE_KEYS[i]) return static_cast<DataModule>(i);
    return MODULE_COUNT;
}

vector<FileRecord> collectFileRecords(const FileSystem& fileSystem)
{
    vector<FileRecord> records;
    collectRecursive(fileSystem.getRoot(), "Root", records);
    return records;
}

bool KernelSession::hasData(DataModule module) const
{
    switch (module)
    {
    case MODULE_PROCESS: return processes.count() > 0;
    case MODULE_CPU: return !cpu.processes.empty();
    case MODULE_MEMORY: return !memory.blocks.empty();
    case MODULE_PAGING: return !paging.references.empty();
    case MODULE_DEADLOCK: return deadlock.vertices > 0;
    case MODULE_FILESYSTEM: return !fileSystem.isEmpty();
    case MODULE_DISK: return !disk.requests.empty();
    default: return false;
    }
}

string KernelSession::describe(DataModule module) const
{
    return hasData(module) ? describeSnapshot(captureSnapshot(module, *this)) : "empty";
}

bool KernelSession::hasUnsavedChanges() const
{
    for (int i = 0; i < MODULE_COUNT; i++)
        if (modified[i]) return true;
    return false;
}

ModuleSnapshot captureSnapshot(DataModule module, const KernelSession& session)
{
    ModuleSnapshot snapshot;
    snapshot.module = module;

    switch (module)
    {
    case MODULE_PROCESS:
        for (const ProcessNode* node = session.processes.getHead(); node != nullptr; node = node->next)
            snapshot.processes.push_back(node->process);
        break;
    case MODULE_CPU: snapshot.cpu = session.cpu; break;
    case MODULE_MEMORY: snapshot.memory = session.memory; break;
    case MODULE_PAGING: snapshot.paging = session.paging; break;
    case MODULE_DEADLOCK: snapshot.deadlock = session.deadlock; break;
    case MODULE_FILESYSTEM: snapshot.files = collectFileRecords(session.fileSystem); break;
    case MODULE_DISK: snapshot.disk = session.disk; break;
    default: break;
    }

    return snapshot;
}

string describeSnapshot(const ModuleSnapshot& s)
{
    ostringstream out;
    auto plural = [](size_t n, const char* word) {
        ostringstream text;
        text << n << ' ';
        if (n == 1) text << word;
        else if (string(word) == "process") text << "processes";
        else if (string(word) == "vertex") text << "vertices";
        else text << word << 's';
        return text.str();
    };
    auto algorithm = [](const string& name) { return name == "NONE" ? string("no algorithm run") : name; };

    switch (s.module)
    {
    case MODULE_PROCESS:
        out << plural(s.processes.size(), "process");
        break;
    case MODULE_CPU:
        out << plural(s.cpu.processes.size(), "process") << ", " << algorithm(s.cpu.algorithm);
        if (s.cpu.algorithm == "RR") out << " (q=" << s.cpu.quantum << ")";
        break;
    case MODULE_MEMORY:
        out << plural(s.memory.blocks.size(), "block") << ", " << plural(s.memory.processes.size(), "process") << ", " << algorithm(s.memory.algorithm);
        break;
    case MODULE_PAGING:
        out << plural(s.paging.references.size(), "reference") << ", " << plural(s.paging.frames, "frame") << ", " << algorithm(s.paging.algorithm);
        break;
    case MODULE_DEADLOCK:
        out << plural(s.deadlock.vertices, "vertex") << ", " << plural(s.deadlock.edges.size(), "edge");
        break;
    case MODULE_FILESYSTEM:
    {
        size_t directories = 0;
        for (const FileRecord& record : s.files)
            if (record.isDirectory) directories++;
        out << directories << (directories == 1 ? " directory, " : " directories, ") << plural(s.files.size() - directories, "file");
        break;
    }
    case MODULE_DISK:
        out << plural(s.disk.requests.size(), "request") << ", head " << s.disk.head << ", " << algorithm(s.disk.algorithm);
        break;
    default:
        out << "unknown module";
    }

    return out.str();
}

bool validateSnapshot(const ModuleSnapshot& s, string& error)
{
    switch (s.module)
    {
    case MODULE_PROCESS:
        return validateProcesses(s.processes, error);

    case MODULE_CPU:
        if (!validateProcesses(s.cpu.processes, error)) return false;
        if (!oneOf(s.cpu.algorithm, CPU_ALGORITHMS, 5)) { error = "unknown CPU algorithm \"" + s.cpu.algorithm + "\""; return false; }
        if (s.cpu.quantum < 0 || (s.cpu.algorithm == "RR" && s.cpu.quantum <= 0)) { error = "time quantum must be a positive integer"; return false; }
        return true;

    case MODULE_MEMORY:
        if (s.memory.blocks.empty() || !allPositive(s.memory.blocks)) { error = "memory block sizes must be positive and there must be at least one"; return false; }
        if (s.memory.processes.empty() || !allPositive(s.memory.processes)) { error = "process memory requirements must be positive and there must be at least one"; return false; }
        if (!oneOf(s.memory.algorithm, MEMORY_ALGORITHMS, 4)) { error = "unknown allocation algorithm \"" + s.memory.algorithm + "\""; return false; }
        if (!s.memory.allocation.empty())
        {
            if (s.memory.allocation.size() != s.memory.processes.size()) { error = "allocation list must have one entry per process"; return false; }
            for (int block : s.memory.allocation)
                if (block < 0 || block > static_cast<int>(s.memory.blocks.size())) { error = "allocation refers to a block that does not exist"; return false; }
        }
        return true;

    case MODULE_PAGING:
        if (s.paging.references.empty()) { error = "the reference string is empty"; return false; }
        for (int page : s.paging.references)
            if (page < 0) { error = "page numbers must be 0 or greater"; return false; }
        if (s.paging.frames <= 0) { error = "number of frames must be positive"; return false; }
        if (!oneOf(s.paging.algorithm, PAGING_ALGORITHMS, 4)) { error = "unknown page replacement algorithm \"" + s.paging.algorithm + "\""; return false; }
        return true;

    case MODULE_DEADLOCK:
        if (s.deadlock.vertices <= 0) { error = "number of vertices must be positive"; return false; }
        for (const DeadlockEdge& edge : s.deadlock.edges)
            if (edge.source < 0 || edge.source >= s.deadlock.vertices || edge.destination < 0 || edge.destination >= s.deadlock.vertices)
            {
                ostringstream text;
                text << "edge " << edge.source << " -> " << edge.destination << " uses a vertex outside 0 to " << s.deadlock.vertices - 1;
                error = text.str();
                return false;
            }
        return true;

    case MODULE_FILESYSTEM:
    {
        if (s.files.empty()) { error = "it contains no files or directories"; return false; }
        set<string> names;
        set<string> directories;
        directories.insert("Root");
        for (const FileRecord& record : s.files)
        {
            if (!validEntryName(record.name)) { error = "\"" + record.name + "\" is not a valid name (no spaces, slashes, '.', '..' or 'Root')"; return false; }
            if (!names.insert(record.name).second) { error = "\"" + record.name + "\" appears more than once; the console file system needs unique names"; return false; }
            if (!directories.count(record.parentPath)) { error = "parent directory " + record.parentPath + " of \"" + record.name + "\" is missing or listed after it"; return false; }
            if (record.isDirectory) directories.insert(record.parentPath + "/" + record.name);
        }
        return true;
    }

    case MODULE_DISK:
        if (s.disk.requests.empty() || s.disk.requests.size() > 10000) { error = "there must be between 1 and 10000 requests"; return false; }
        if (s.disk.diskSize <= 0) { error = "disk size must be positive"; return false; }
        if (s.disk.head < 0 || s.disk.head >= s.disk.diskSize) { error = "head position must be within the disk"; return false; }
        for (int request : s.disk.requests)
            if (request < 0 || request >= s.disk.diskSize) { error = "every request must be between 0 and disk size - 1"; return false; }
        if (s.disk.direction != 0 && s.disk.direction != 1) { error = "direction must be 0 (left) or 1 (right)"; return false; }
        if (!oneOf(s.disk.algorithm, DISK_ALGORITHMS, 5)) { error = "unknown disk algorithm \"" + s.disk.algorithm + "\""; return false; }
        return true;

    default:
        error = "unknown module";
        return false;
    }
}

bool applySnapshot(const ModuleSnapshot& s, KernelSession& session, string& error)
{
    if (!validateSnapshot(s, error)) return false;

    switch (s.module)
    {
    case MODULE_PROCESS:
        // Replace rather than merge, so loading twice never duplicates a PID.
        session.processes.clear();
        for (const Process& p : s.processes)
            session.processes.insertProcess(p);
        break;

    case MODULE_CPU:
        session.cpu = s.cpu;
        break;

    case MODULE_MEMORY:
    {
        session.memory = s.memory;
        // Allocation is derived data: recompute it with the console's algorithm so it
        // always matches the restored inputs.
        session.memory.allocation.clear();
        int strategy = strategyFor(s.memory.algorithm);
        if (strategy != 0)
        {
            vector<int> allocation(s.memory.processes.size(), -1);
            MemoryAllocation::computeAllocation(s.memory.blocks.data(), static_cast<int>(s.memory.blocks.size()),
                                                s.memory.processes.data(), static_cast<int>(s.memory.processes.size()),
                                                strategy, allocation.data());
            for (int block : allocation)
                session.memory.allocation.push_back(block + 1);
        }
        break;
    }

    case MODULE_PAGING:
        session.paging = s.paging;
        break;

    case MODULE_DEADLOCK:
        session.deadlock = s.deadlock;
        break;

    case MODULE_FILESYSTEM:
    {
        // Rehearse on a scratch tree first so a failure cannot leave the real tree half-built.
        FileSystem rehearsal;
        if (!buildFileSystem(s.files, rehearsal, error)) return false;
        session.fileSystem.clear();
        buildFileSystem(s.files, session.fileSystem, error);
        break;
    }

    case MODULE_DISK:
        session.disk = s.disk;
        break;

    default:
        error = "unknown module";
        return false;
    }

    session.modified[s.module] = false;
    return true;
}
