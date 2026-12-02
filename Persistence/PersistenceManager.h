#ifndef PERSISTENCE_MANAGER_H
#define PERSISTENCE_MANAGER_H

#include <ostream>
#include <string>
#include <vector>

#include "SessionData.h"

struct PersistenceResult
{
    bool ok;
    std::string message;
};

// Saves and loads module data as plain-text .kcd files, one file per module,
// in a storage directory (default "storage", or $KERNELCRAFT_STORAGE).
//
// Confirmation prompts are the caller's job: these functions do exactly what
// they are asked, and check hasSavedData()/KernelSession::hasData() first.
class PersistenceManager
{
private:
    std::string directory;

public:
    explicit PersistenceManager(const std::string& storageDirectory = defaultStorageDirectory());

    static std::string defaultStorageDirectory();
    const std::string& storageDirectory() const;
    std::string filePath(DataModule module) const;

    bool hasSavedData(DataModule module) const;
    // Parses and validates the saved file without touching active data.
    PersistenceResult readSaved(DataModule module, ModuleSnapshot& snapshot) const;

    // Writes the module's active data. Refuses when the module has no data.
    PersistenceResult saveData(DataModule module, KernelSession& session);
    // Replaces the module's active data. Active data is untouched on failure.
    PersistenceResult loadData(DataModule module, KernelSession& session);
    PersistenceResult viewSavedData(DataModule module, std::ostream& out) const;
    // Deletes the saved file only; active data is never touched.
    PersistenceResult clearSavedData(DataModule module);

    // Saves every module that has active data; skips empty modules.
    std::vector<PersistenceResult> saveAllData(KernelSession& session);
    // Loads every module that has a saved file; a bad file does not stop the others.
    std::vector<PersistenceResult> loadAllData(KernelSession& session);

    // Writes all saved modules into one data file (the format the browser exports).
    PersistenceResult exportAll(const std::string& path) const;
    // Parses a data file that may hold one or more module sections.
    PersistenceResult readDataFile(const std::string& path, std::vector<ModuleSnapshot>& sections) const;
    // Stores an already-validated snapshot as the module's saved file, keeping its timestamp.
    PersistenceResult storeSnapshot(const ModuleSnapshot& snapshot);

    // Exposed for tests and for the browser-compatible format.
    static std::string serialize(const std::vector<ModuleSnapshot>& sections);
    static PersistenceResult parse(const std::string& text, const std::string& source, std::vector<ModuleSnapshot>& sections);
    static std::string currentTimestamp();

private:
    PersistenceResult writeFile(const std::string& path, const std::string& content) const;
};

#endif
