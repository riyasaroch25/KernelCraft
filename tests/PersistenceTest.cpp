// Exercises PersistenceManager against a scratch storage directory.
// Usage: PersistenceTest <storage-directory>
#include "../Persistence/PersistenceManager.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace
{
int failures = 0;

#define CHECK(condition)                                                         \
    do                                                                           \
    {                                                                            \
        if (!(condition))                                                        \
        {                                                                        \
            cerr << "FAILED (line " << __LINE__ << "): " #condition "\n";     \
            failures++;                                                          \
        }                                                                        \
    } while (0)

bool contains(const string& text, const string& part) { return text.find(part) != string::npos; }

bool exists(const string& path)
{
    ifstream file(path.c_str());
    return file.good();
}

void writeText(const string& path, const string& text)
{
    ofstream out(path.c_str(), ios::binary | ios::trunc);
    out << text;
}

// Module data as text, ignoring the save time, for exact comparisons.
string body(DataModule module, const KernelSession& session)
{
    ModuleSnapshot snapshot = captureSnapshot(module, session);
    snapshot.savedAt = "-";
    return PersistenceManager::serialize(vector<ModuleSnapshot>(1, snapshot));
}

void addProcess(ProcessManager& manager, int pid, const string& name, int arrival, int burst, int priority, const string& status)
{
    Process p;
    p.pid = pid;
    p.name = name;
    p.arrivalTime = arrival;
    p.burstTime = burst;
    p.priority = priority;
    p.status = status;
    manager.insertProcess(p);
}

// Data typed the way a user would enter it in each console menu.
void fill(KernelSession& s)
{
    addProcess(s.processes, 1, "init", 0, 5, 2, "Ready");
    addProcess(s.processes, 7, "50%off", 3, 9, 0, "Waiting");

    Process p;
    p.pid = 2; p.name = "shell"; p.arrivalTime = 1; p.burstTime = 3; p.priority = 1; p.status = "Ready";
    s.cpu.processes.push_back(p);
    p.pid = 3; p.name = "logger"; p.arrivalTime = 2; p.burstTime = 8; p.priority = 4;
    s.cpu.processes.push_back(p);
    s.cpu.algorithm = "RR";
    s.cpu.quantum = 3;

    s.memory.blocks = {100, 500, 200, 300, 600};
    s.memory.processes = {212, 417, 112, 426};
    s.memory.algorithm = "BEST_FIT";
    s.memory.allocation = {4, 2, 3, 5};

    s.paging.references = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    s.paging.frames = 3;
    s.paging.algorithm = "LRU";

    s.deadlock.vertices = 4;
    s.deadlock.edges = {{0, 1}, {1, 2}, {2, 0}, {2, 3}};

    s.fileSystem.createDirectory("docs", "Root");
    s.fileSystem.createFile("readme.md", "docs");
    s.fileSystem.createDirectory("src", "Root");
    s.fileSystem.createFile("main.cpp", "src");

    s.disk.requests = {82, 170, 43, 140, 24, 16, 190};
    s.disk.head = 50;
    s.disk.diskSize = 200;
    s.disk.direction = 1;
    s.disk.algorithm = "SCAN";

    for (int i = 0; i < MODULE_COUNT; i++) s.modified[i] = true;
}

const string HEADER = "KERNELCRAFT_DATA 1\n";
}

int main(int argc, char** argv)
{
    string directory = argc > 1 ? argv[1] : "persistence_test_storage";
    PersistenceManager store(directory);
    for (int i = 0; i < MODULE_COUNT; i++) std::remove(store.filePath(static_cast<DataModule>(i)).c_str());

    // Nothing to save in an empty session, and no file appears.
    {
        KernelSession empty;
        PersistenceResult r = store.saveData(MODULE_PROCESS, empty);
        CHECK(!r.ok && contains(r.message, "no active data"));
        CHECK(!store.hasSavedData(MODULE_PROCESS));
    }

    KernelSession original;
    fill(original);
    string before[MODULE_COUNT];
    for (int i = 0; i < MODULE_COUNT; i++) before[i] = body(static_cast<DataModule>(i), original);

    // Scenario 5: save one module on its own.
    CHECK(store.saveData(MODULE_PROCESS, original).ok);
    CHECK(store.hasSavedData(MODULE_PROCESS));
    CHECK(!store.hasSavedData(MODULE_CPU));
    CHECK(!original.modified[MODULE_PROCESS]);
    CHECK(original.modified[MODULE_CPU]);

    // Scenario 6: save all modules together.
    vector<PersistenceResult> saved = store.saveAllData(original);
    CHECK(saved.size() == MODULE_COUNT);
    for (const PersistenceResult& r : saved) CHECK(r.ok);
    CHECK(!original.hasUnsavedChanges());
    CHECK(!exists(store.filePath(MODULE_CPU) + ".tmp") && !exists(store.filePath(MODULE_CPU) + ".bak"));

    // Saving never changes active data.
    for (int i = 0; i < MODULE_COUNT; i++) CHECK(body(static_cast<DataModule>(i), original) == before[i]);

    // Scenario 7: a "restarted" session loads only one module.
    {
        KernelSession restarted;
        CHECK(store.loadData(MODULE_PAGING, restarted).ok);
        CHECK(body(MODULE_PAGING, restarted) == before[MODULE_PAGING]);
        CHECK(!restarted.hasData(MODULE_PROCESS) && !restarted.hasData(MODULE_DISK));
    }

    // Scenarios 3, 4, 8: load everything into a fresh session; every value matches.
    KernelSession restored;
    vector<PersistenceResult> loaded = store.loadAllData(restored);
    CHECK(loaded.size() == MODULE_COUNT);
    for (const PersistenceResult& r : loaded) CHECK(r.ok);
    for (int i = 0; i < MODULE_COUNT; i++) CHECK(body(static_cast<DataModule>(i), restored) == before[i]);
    CHECK(restored.processes.searchProcess(7) != nullptr && restored.processes.searchProcess(7)->process.name == "50%off");
    CHECK(restored.fileSystem.search("readme.md") && restored.fileSystem.search("main.cpp"));

    // Loading again replaces instead of duplicating.
    CHECK(store.loadData(MODULE_PROCESS, restored).ok);
    CHECK(store.loadData(MODULE_FILESYSTEM, restored).ok);
    CHECK(restored.processes.count() == 2);
    CHECK(collectFileRecords(restored.fileSystem).size() == 4);

    // Memory allocation is recomputed with the console algorithm on load.
    CHECK(restored.memory.allocation == vector<int>({4, 2, 3, 5}));

    // Viewing prints the records without changing anything.
    {
        ostringstream view;
        CHECK(store.viewSavedData(MODULE_PROCESS, view).ok);
        CHECK(contains(view.str(), "init") && contains(view.str(), "Waiting"));
    }

    // Scenario 10: damaged files are rejected and active data stays as it was.
    {
        string cpuPath = store.filePath(MODULE_CPU);
        string cpuBefore = body(MODULE_CPU, restored);

        writeText(cpuPath, "this is not KernelCraft data\n");
        PersistenceResult r = store.loadData(MODULE_CPU, restored);
        CHECK(!r.ok && contains(r.message, "not a KernelCraft data file"));

        writeText(cpuPath, HEADER + "MODULE cpu\nSAVED 2026-01-01T00:00:00\nALGORITHM RR\nQUANTUM 2\nPROCESS 1 a 0 5 1 Ready\n");
        r = store.loadData(MODULE_CPU, restored);
        CHECK(!r.ok && contains(r.message, "ends before END"));

        writeText(cpuPath, HEADER + "MODULE cpu\nSAVED 2026-01-01T00:00:00\nALGORITHM RR\nQUANTUM 2\nPROCESS 1 a 0 0 1 Ready\nEND\n");
        r = store.loadData(MODULE_CPU, restored);
        CHECK(!r.ok && contains(r.message, "burst time"));

        writeText(cpuPath, HEADER + "MODULE cpu\nSAVED 2026-01-01T00:00:00\nALGORITHM RR\nQUANTUM two\nEND\n");
        r = store.loadData(MODULE_CPU, restored);
        CHECK(!r.ok && contains(r.message, "line 5") && contains(r.message, "whole number"));

        writeText(cpuPath, HEADER + "MODULE disk\nSAVED 2026-01-01T00:00:00\nALGORITHM FCFS\nHEAD 1\nSIZE 9\nDIRECTION 1\nREQUESTS 1 4\nEND\n");
        r = store.loadData(MODULE_CPU, restored);
        CHECK(!r.ok && contains(r.message, "does not contain CPU Scheduling"));

        writeText(cpuPath, "");
        r = store.loadData(MODULE_CPU, restored);
        CHECK(!r.ok && contains(r.message, "empty"));

        CHECK(body(MODULE_CPU, restored) == cpuBefore);
    }

    // Names the console cannot represent are refused with a clear reason.
    {
        vector<ModuleSnapshot> sections;
        PersistenceResult r = PersistenceManager::parse(
            HEADER + "MODULE process\nSAVED 2026-01-01T00:00:00\nPROCESS 4 my%20app 0 2 1 Ready\nEND\n", "browser.kcd", sections);
        CHECK(!r.ok && contains(r.message, "one word"));

        r = PersistenceManager::parse(
            HEADER + "MODULE filesystem\nSAVED 2026-01-01T00:00:00\nNODE DIR docs Root\nNODE DIR a Root/docs\nNODE DIR docs Root/docs/a\nEND\n", "browser.kcd", sections);
        CHECK(!r.ok && contains(r.message, "more than once"));

        r = PersistenceManager::parse(
            HEADER + "MODULE filesystem\nSAVED 2026-01-01T00:00:00\nNODE FILE x.txt Root/missing\nEND\n", "browser.kcd", sections);
        CHECK(!r.ok && contains(r.message, "missing"));
    }

    // Scenario 9: loading with no saved file fails cleanly.
    {
        std::remove(store.filePath(MODULE_DISK).c_str());
        string diskBefore = body(MODULE_DISK, restored);
        PersistenceResult r = store.loadData(MODULE_DISK, restored);
        CHECK(!r.ok && contains(r.message, "No saved data"));
        CHECK(body(MODULE_DISK, restored) == diskBefore);
    }

    // Scenarios 11 and 13: clearing one module leaves active data alone.
    CHECK(store.clearSavedData(MODULE_PROCESS).ok);
    CHECK(!store.hasSavedData(MODULE_PROCESS));
    CHECK(restored.processes.count() == 2);
    CHECK(!store.clearSavedData(MODULE_PROCESS).ok);

    // Export everything still saved, then clear all (scenario 12), then import it back.
    string bundle = directory + "/bundle-export.kcd";
    CHECK(store.saveAllData(original).size() == MODULE_COUNT);
    CHECK(store.exportAll(bundle).ok);
    for (int i = 0; i < MODULE_COUNT; i++) CHECK(store.clearSavedData(static_cast<DataModule>(i)).ok);
    for (int i = 0; i < MODULE_COUNT; i++) CHECK(!store.hasSavedData(static_cast<DataModule>(i)));
    for (int i = 0; i < MODULE_COUNT; i++) CHECK(body(static_cast<DataModule>(i), restored) == before[i]);

    vector<ModuleSnapshot> sections;
    CHECK(store.readDataFile(bundle, sections).ok);
    CHECK(sections.size() == MODULE_COUNT);
    for (const ModuleSnapshot& section : sections) CHECK(store.storeSnapshot(section).ok);

    KernelSession imported;
    for (const PersistenceResult& r : store.loadAllData(imported)) CHECK(r.ok);
    for (int i = 0; i < MODULE_COUNT; i++) CHECK(body(static_cast<DataModule>(i), imported) == before[i]);

    for (int i = 0; i < MODULE_COUNT; i++) std::remove(store.filePath(static_cast<DataModule>(i)).c_str());
    std::remove(bundle.c_str());

    if (failures == 0) cout << "Persistence tests passed.\n";
    return failures == 0 ? 0 : 1;
}
