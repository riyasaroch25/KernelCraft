#include "PersistenceManager.h"

#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#endif

using namespace std;

namespace
{
const char* FORMAT_HEADER = "KERNELCRAFT_DATA";
const int FORMAT_VERSION = 1;

// Strings are stored as single tokens: '%', whitespace and control characters
// become %XX so names with spaces (from the browser) survive a round trip.
string encodeToken(const string& value)
{
    static const char* hex = "0123456789ABCDEF";
    string out;
    for (unsigned char ch : value)
    {
        if (ch == '%' || ch <= 0x20 || ch == 0x7F)
        {
            out += '%';
            out += hex[ch >> 4];
            out += hex[ch & 15];
        }
        else
        {
            out += static_cast<char>(ch);
        }
    }
    return out;
}

int hexDigit(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

bool decodeToken(const string& token, string& out)
{
    out.clear();
    for (size_t i = 0; i < token.size(); i++)
    {
        if (token[i] != '%')
        {
            out += token[i];
            continue;
        }
        if (i + 2 >= token.size()) return false; // '%' must be followed by two hex digits
        int high = hexDigit(token[i + 1]), low = hexDigit(token[i + 2]);
        if (high < 0 || low < 0) return false;
        out += static_cast<char>(high * 16 + low);
        i += 2;
    }
    return true;
}

// Strict integer parse: the whole token must be a number that fits in an int.
bool parseInt(const string& token, int& value)
{
    if (token.empty()) return false;
    errno = 0;
    char* end = nullptr;
    long parsed = strtol(token.c_str(), &end, 10);
    if (errno != 0 || end == token.c_str() || *end != '\0' || parsed < INT_MIN || parsed > INT_MAX) return false;
    value = static_cast<int>(parsed);
    return true;
}

string numberText(long value)
{
    ostringstream out;
    out << value;
    return out.str();
}

string displayTime(const string& savedAt)
{
    string text = savedAt;
    size_t t = text.find('T');
    if (t != string::npos) text[t] = ' ';
    return text;
}

bool fileExists(const string& path)
{
    ifstream file(path.c_str(), ios::binary);
    return file.good();
}

bool readText(const string& path, string& text, string& error)
{
    ifstream file(path.c_str(), ios::binary);
    if (!file)
    {
        error = "could not open " + path + " for reading";
        return false;
    }
    ostringstream content;
    content << file.rdbuf();
    if (file.bad())
    {
        error = "an error occurred while reading " + path;
        return false;
    }
    text = content.str();
    return true;
}

bool makeDirectory(const string& path)
{
#ifdef _WIN32
    int status = _mkdir(path.c_str());
#else
    int status = mkdir(path.c_str(), 0755);
#endif
    return status == 0 || errno == EEXIST;
}

// Creates every missing directory along the path, like "mkdir -p".
bool createDirectories(const string& path, string& error)
{
    if (path.empty()) return true;
    for (size_t i = 1; i <= path.size(); i++)
    {
        if (i != path.size() && path[i] != '/' && path[i] != '\\') continue;
        string part = path.substr(0, i);
        if (part.size() == 2 && part[1] == ':') continue; // drive letter such as "C:"
        if (!makeDirectory(part))
        {
            error = "could not create storage directory " + part + " (" + strerror(errno) + ")";
            return false;
        }
    }
    return true;
}

void writeSection(ostream& out, const ModuleSnapshot& s)
{
    out << "MODULE " << moduleKey(s.module) << '\n';
    out << "SAVED " << s.savedAt << '\n';

    auto writeProcess = [&out](const Process& p) {
        out << "PROCESS " << p.pid << ' ' << encodeToken(p.name) << ' ' << p.arrivalTime << ' '
            << p.burstTime << ' ' << p.priority << ' ' << encodeToken(p.status) << '\n';
    };
    auto writeList = [&out](const char* key, const vector<int>& values) {
        out << key << ' ' << values.size();
        for (int value : values) out << ' ' << value;
        out << '\n';
    };

    switch (s.module)
    {
    case MODULE_PROCESS:
        for (const Process& p : s.processes) writeProcess(p);
        break;
    case MODULE_CPU:
        out << "ALGORITHM " << s.cpu.algorithm << '\n';
        out << "QUANTUM " << s.cpu.quantum << '\n';
        for (const Process& p : s.cpu.processes) writeProcess(p);
        break;
    case MODULE_MEMORY:
        out << "ALGORITHM " << s.memory.algorithm << '\n';
        writeList("BLOCKS", s.memory.blocks);
        writeList("PROCESSES", s.memory.processes);
        if (!s.memory.allocation.empty()) writeList("ALLOCATION", s.memory.allocation);
        break;
    case MODULE_PAGING:
        out << "ALGORITHM " << s.paging.algorithm << '\n';
        out << "FRAMES " << s.paging.frames << '\n';
        writeList("REFERENCES", s.paging.references);
        break;
    case MODULE_DEADLOCK:
        out << "VERTICES " << s.deadlock.vertices << '\n';
        for (const DeadlockEdge& edge : s.deadlock.edges)
            out << "EDGE " << edge.source << ' ' << edge.destination << '\n';
        break;
    case MODULE_FILESYSTEM:
        for (const FileRecord& record : s.files)
            out << "NODE " << (record.isDirectory ? "DIR " : "FILE ") << encodeToken(record.name) << ' '
                << encodeToken(record.parentPath) << '\n';
        break;
    case MODULE_DISK:
        out << "ALGORITHM " << s.disk.algorithm << '\n';
        out << "HEAD " << s.disk.head << '\n';
        out << "SIZE " << s.disk.diskSize << '\n';
        out << "DIRECTION " << s.disk.direction << '\n';
        writeList("REQUESTS", s.disk.requests);
        break;
    default:
        break;
    }

    out << "END\n";
}

// Fields every section of a module must contain (besides SAVED).
vector<string> requiredFields(DataModule module)
{
    switch (module)
    {
    case MODULE_CPU: return {"ALGORITHM", "QUANTUM"};
    case MODULE_MEMORY: return {"ALGORITHM", "BLOCKS", "PROCESSES"};
    case MODULE_PAGING: return {"ALGORITHM", "FRAMES", "REFERENCES"};
    case MODULE_DEADLOCK: return {"VERTICES"};
    case MODULE_DISK: return {"ALGORITHM", "HEAD", "SIZE", "DIRECTION", "REQUESTS"};
    default: return {};
    }
}

// Parses one field line into the snapshot. Returns false with error set on bad input.
bool parseField(const vector<string>& t, ModuleSnapshot& s, string& error)
{
    const string& key = t[0];
    auto expect = [&](size_t count) {
        if (t.size() == count) return true;
        error = key + " expects " + numberText(static_cast<long>(count - 1)) + " value(s)";
        return false;
    };
    auto readInt = [&](const string& token, int& value, const char* what) {
        if (parseInt(token, value)) return true;
        error = string(what) + " \"" + token + "\" is not a whole number";
        return false;
    };
    auto readList = [&](vector<int>& values) {
        int count;
        if (t.size() < 2 || !parseInt(t[1], count) || count < 0) { error = key + " must start with a count"; return false; }
        if (t.size() != static_cast<size_t>(count) + 2) { error = key + " says " + t[1] + " values but has " + numberText(static_cast<long>(t.size()) - 2); return false; }
        values.clear();
        for (size_t i = 2; i < t.size(); i++)
        {
            int value;
            if (!readInt(t[i], value, "value")) return false;
            values.push_back(value);
        }
        return true;
    };
    auto readProcess = [&](vector<Process>& list) {
        if (!expect(7)) return false;
        Process p;
        if (!readInt(t[1], p.pid, "PID") || !readInt(t[3], p.arrivalTime, "arrival time") ||
            !readInt(t[4], p.burstTime, "burst time") || !readInt(t[5], p.priority, "priority")) return false;
        if (!decodeToken(t[2], p.name) || !decodeToken(t[6], p.status)) { error = "badly escaped text"; return false; }
        list.push_back(p);
        return true;
    };

    switch (s.module)
    {
    case MODULE_PROCESS:
        if (key == "PROCESS") return readProcess(s.processes);
        break;
    case MODULE_CPU:
        if (key == "PROCESS") return readProcess(s.cpu.processes);
        if (key == "ALGORITHM") { if (!expect(2)) return false; s.cpu.algorithm = t[1]; return true; }
        if (key == "QUANTUM") return expect(2) && readInt(t[1], s.cpu.quantum, "quantum");
        break;
    case MODULE_MEMORY:
        if (key == "ALGORITHM") { if (!expect(2)) return false; s.memory.algorithm = t[1]; return true; }
        if (key == "BLOCKS") return readList(s.memory.blocks);
        if (key == "PROCESSES") return readList(s.memory.processes);
        if (key == "ALLOCATION") return readList(s.memory.allocation);
        break;
    case MODULE_PAGING:
        if (key == "ALGORITHM") { if (!expect(2)) return false; s.paging.algorithm = t[1]; return true; }
        if (key == "FRAMES") return expect(2) && readInt(t[1], s.paging.frames, "frame count");
        if (key == "REFERENCES") return readList(s.paging.references);
        break;
    case MODULE_DEADLOCK:
        if (key == "VERTICES") return expect(2) && readInt(t[1], s.deadlock.vertices, "vertex count");
        if (key == "EDGE")
        {
            DeadlockEdge edge;
            if (!expect(3) || !readInt(t[1], edge.source, "vertex") || !readInt(t[2], edge.destination, "vertex")) return false;
            s.deadlock.edges.push_back(edge);
            return true;
        }
        break;
    case MODULE_FILESYSTEM:
        if (key == "NODE")
        {
            if (!expect(4)) return false;
            if (t[1] != "DIR" && t[1] != "FILE") { error = "NODE type must be DIR or FILE"; return false; }
            FileRecord record;
            record.isDirectory = t[1] == "DIR";
            if (!decodeToken(t[2], record.name) || !decodeToken(t[3], record.parentPath)) { error = "badly escaped text"; return false; }
            s.files.push_back(record);
            return true;
        }
        break;
    case MODULE_DISK:
        if (key == "ALGORITHM") { if (!expect(2)) return false; s.disk.algorithm = t[1]; return true; }
        if (key == "HEAD") return expect(2) && readInt(t[1], s.disk.head, "head position");
        if (key == "SIZE") return expect(2) && readInt(t[1], s.disk.diskSize, "disk size");
        if (key == "DIRECTION") return expect(2) && readInt(t[1], s.disk.direction, "direction");
        if (key == "REQUESTS") return readList(s.disk.requests);
        break;
    default:
        break;
    }

    error = "unknown field \"" + key + "\" for module " + moduleKey(s.module);
    return false;
}

void printSnapshot(const ModuleSnapshot& s, ostream& out)
{
    auto printList = [&out](const char* label, const vector<int>& values) {
        out << label;
        for (size_t i = 0; i < values.size(); i++) out << (i ? " " : "") << values[i];
        out << '\n';
    };
    auto printProcesses = [&out](const vector<Process>& processes) {
        out << left << setw(8) << "PID" << setw(16) << "Name" << setw(10) << "Arrival" << setw(8) << "Burst"
            << setw(10) << "Priority" << "Status\n";
        out << "----------------------------------------------------------\n";
        for (const Process& p : processes)
            out << left << setw(8) << p.pid << setw(16) << p.name << setw(10) << p.arrivalTime << setw(8) << p.burstTime
                << setw(10) << p.priority << p.status << '\n';
    };

    switch (s.module)
    {
    case MODULE_PROCESS:
        printProcesses(s.processes);
        break;
    case MODULE_CPU:
        out << "Algorithm: " << s.cpu.algorithm;
        if (s.cpu.algorithm == "RR" || s.cpu.quantum > 0) out << "   Time quantum: " << s.cpu.quantum;
        out << "\n";
        printProcesses(s.cpu.processes);
        break;
    case MODULE_MEMORY:
        out << "Algorithm: " << s.memory.algorithm << '\n';
        printList("Block sizes:   ", s.memory.blocks);
        printList("Process sizes: ", s.memory.processes);
        if (!s.memory.allocation.empty())
        {
            out << left << setw(10) << "Process" << setw(10) << "Size" << "Block\n";
            for (size_t i = 0; i < s.memory.allocation.size(); i++)
            {
                out << left << setw(10) << ("P" + numberText(static_cast<long>(i) + 1)) << setw(10) << s.memory.processes[i];
                if (s.memory.allocation[i] == 0) out << "Not allocated\n";
                else out << "B" << s.memory.allocation[i] << '\n';
            }
        }
        break;
    case MODULE_PAGING:
        out << "Algorithm: " << s.paging.algorithm << "   Frames: " << s.paging.frames << '\n';
        printList("Reference string: ", s.paging.references);
        break;
    case MODULE_DEADLOCK:
        out << "Vertices: " << s.deadlock.vertices << "   Edges: " << s.deadlock.edges.size() << '\n';
        for (const DeadlockEdge& edge : s.deadlock.edges)
            out << "  " << edge.source << " -> " << edge.destination << '\n';
        break;
    case MODULE_FILESYSTEM:
        out << left << setw(8) << "Type" << setw(24) << "Name" << "Parent\n";
        out << "----------------------------------------------------------\n";
        for (const FileRecord& record : s.files)
            out << left << setw(8) << (record.isDirectory ? "DIR" : "FILE") << setw(24) << record.name << record.parentPath << '\n';
        break;
    case MODULE_DISK:
        out << "Algorithm: " << s.disk.algorithm << "   Head: " << s.disk.head << "   Disk size: " << s.disk.diskSize
            << "   Direction: " << (s.disk.direction == 1 ? "right" : "left") << '\n';
        printList("Requests: ", s.disk.requests);
        break;
    default:
        break;
    }
}
}

PersistenceManager::PersistenceManager(const string& storageDirectory) : directory(storageDirectory) {}

string PersistenceManager::defaultStorageDirectory()
{
    const char* fromEnvironment = getenv("KERNELCRAFT_STORAGE");
    return (fromEnvironment != nullptr && *fromEnvironment != '\0') ? string(fromEnvironment) : string("storage");
}

const string& PersistenceManager::storageDirectory() const { return directory; }

string PersistenceManager::filePath(DataModule module) const
{
    string base = directory;
    if (!base.empty() && base[base.size() - 1] != '/' && base[base.size() - 1] != '\\') base += '/';
    return base + moduleKey(module) + ".kcd";
}

string PersistenceManager::currentTimestamp()
{
    time_t now = time(nullptr);
    char buffer[32] = "";
    tm* local = localtime(&now);
    if (local != nullptr) strftime(buffer, sizeof buffer, "%Y-%m-%dT%H:%M:%S", local);
    return buffer;
}

string PersistenceManager::serialize(const vector<ModuleSnapshot>& sections)
{
    ostringstream out;
    out << FORMAT_HEADER << ' ' << FORMAT_VERSION << '\n';
    for (const ModuleSnapshot& section : sections) writeSection(out, section);
    return out.str();
}

PersistenceResult PersistenceManager::parse(const string& text, const string& source, vector<ModuleSnapshot>& sections)
{
    sections.clear();
    istringstream input(text);
    string line;
    int lineNumber = 0;
    bool headerSeen = false, inSection = false;
    ModuleSnapshot current;
    set<string> seenFields;
    set<int> seenModules;

    auto fail = [&](const string& message) {
        sections.clear();
        return PersistenceResult{false, source + ", line " + numberText(lineNumber) + ": " + message};
    };

    while (getline(input, line))
    {
        lineNumber++;
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);

        istringstream fields(line);
        vector<string> t;
        string token;
        while (fields >> token) t.push_back(token);
        if (t.empty() || t[0][0] == '#') continue;

        if (!headerSeen)
        {
            int version;
            if (t[0] != FORMAT_HEADER || t.size() != 2 || !parseInt(t[1], version))
                return fail("not a KernelCraft data file (it must start with \"KERNELCRAFT_DATA 1\")");
            if (version != FORMAT_VERSION)
                return fail("format version " + t[1] + " is not supported; this build reads version 1");
            headerSeen = true;
            continue;
        }

        if (!inSection)
        {
            if (t[0] != "MODULE" || t.size() != 2) return fail("expected \"MODULE <name>\" but found \"" + t[0] + "\"");
            DataModule module = moduleFromKey(t[1]);
            if (module == MODULE_COUNT) return fail("unknown module \"" + t[1] + "\"");
            if (!seenModules.insert(module).second) return fail("module \"" + t[1] + "\" appears more than once");
            current = ModuleSnapshot();
            current.module = module;
            seenFields.clear();
            inSection = true;
            continue;
        }

        if (t[0] == "MODULE") return fail("MODULE " + (t.size() > 1 ? t[1] : string()) + " starts before END of " + moduleKey(current.module));

        if (t[0] == "END")
        {
            if (!seenFields.count("SAVED")) return fail(string(moduleKey(current.module)) + " is missing its SAVED time");
            for (const string& field : requiredFields(current.module))
                if (!seenFields.count(field)) return fail(string(moduleKey(current.module)) + " is missing " + field);
            string error;
            if (!validateSnapshot(current, error)) return fail(string(moduleTitle(current.module)) + " data is invalid: " + error);
            sections.push_back(current);
            inSection = false;
            continue;
        }

        bool repeatable = t[0] == "PROCESS" || t[0] == "EDGE" || t[0] == "NODE";
        if (!repeatable && !seenFields.insert(t[0]).second) return fail(t[0] + " appears twice in " + moduleKey(current.module));

        if (t[0] == "SAVED")
        {
            if (t.size() != 2) return fail("SAVED expects one timestamp");
            current.savedAt = t[1];
            continue;
        }

        string error;
        if (!parseField(t, current, error)) return fail(error);
    }

    if (!headerSeen) return PersistenceResult{false, source + ": the file is empty"};
    if (inSection)
        return PersistenceResult{false, source + ": the file ends before END of module " + moduleKey(current.module) +
                                            "; it may be incomplete or damaged"};
    if (sections.empty()) return PersistenceResult{false, source + ": the file contains no module data"};
    return PersistenceResult{true, ""};
}

PersistenceResult PersistenceManager::writeFile(const string& path, const string& content) const
{
    // Write a temporary file first and swap it in, so a failed write never
    // destroys the previous saved copy.
    string temporary = path + ".tmp", backup = path + ".bak";
    {
        ofstream out(temporary.c_str(), ios::binary | ios::trunc);
        if (!out) return PersistenceResult{false, "could not open " + temporary + " for writing"};
        out << content;
        out.flush();
        if (!out)
        {
            out.close();
            std::remove(temporary.c_str());
            return PersistenceResult{false, "could not write " + temporary + " (disk full or read-only?)"};
        }
    }

    bool hadPrevious = fileExists(path);
    if (hadPrevious)
    {
        std::remove(backup.c_str());
        if (std::rename(path.c_str(), backup.c_str()) != 0)
        {
            std::remove(temporary.c_str());
            return PersistenceResult{false, "could not replace " + path + " (" + strerror(errno) + ")"};
        }
    }
    if (std::rename(temporary.c_str(), path.c_str()) != 0)
    {
        string reason = strerror(errno);
        if (hadPrevious) std::rename(backup.c_str(), path.c_str());
        std::remove(temporary.c_str());
        return PersistenceResult{false, "could not write " + path + " (" + reason + ")"};
    }
    if (hadPrevious) std::remove(backup.c_str());
    return PersistenceResult{true, ""};
}

bool PersistenceManager::hasSavedData(DataModule module) const
{
    return fileExists(filePath(module));
}

PersistenceResult PersistenceManager::readSaved(DataModule module, ModuleSnapshot& snapshot) const
{
    string path = filePath(module), text, error;
    if (!fileExists(path)) return PersistenceResult{false, string("No saved data for ") + moduleTitle(module) + "."};
    if (!readText(path, text, error)) return PersistenceResult{false, "Could not read saved " + string(moduleTitle(module)) + " data: " + error};

    vector<ModuleSnapshot> sections;
    PersistenceResult parsed = parse(text, path, sections);
    if (!parsed.ok) return PersistenceResult{false, "Saved " + string(moduleTitle(module)) + " data is damaged: " + parsed.message};
    if (sections.size() != 1 || sections[0].module != module)
        return PersistenceResult{false, path + " does not contain " + moduleTitle(module) + " data."};

    snapshot = sections[0];
    return PersistenceResult{true, ""};
}

PersistenceResult PersistenceManager::saveData(DataModule module, KernelSession& session)
{
    string title = moduleTitle(module);
    if (!session.hasData(module)) return PersistenceResult{false, title + " has no active data to save."};

    ModuleSnapshot snapshot = captureSnapshot(module, session);
    snapshot.savedAt = currentTimestamp();

    string error;
    if (!validateSnapshot(snapshot, error)) return PersistenceResult{false, title + " was not saved: " + error + "."};
    if (!createDirectories(directory, error)) return PersistenceResult{false, title + " was not saved: " + error + "."};

    PersistenceResult written = writeFile(filePath(module), serialize(vector<ModuleSnapshot>(1, snapshot)));
    if (!written.ok) return PersistenceResult{false, title + " was not saved: " + written.message + "."};

    session.modified[module] = false;
    return PersistenceResult{true, title + " saved to " + filePath(module) + " (" + describeSnapshot(snapshot) + ")."};
}

PersistenceResult PersistenceManager::loadData(DataModule module, KernelSession& session)
{
    ModuleSnapshot snapshot;
    PersistenceResult read = readSaved(module, snapshot);
    if (!read.ok) return read;

    string error;
    if (!applySnapshot(snapshot, session, error))
        return PersistenceResult{false, string(moduleTitle(module)) + " was not loaded: " + error + ". Active data was not changed."};

    return PersistenceResult{true, string(moduleTitle(module)) + " loaded (" + describeSnapshot(snapshot) + ", saved " +
                                       displayTime(snapshot.savedAt) + ")."};
}

PersistenceResult PersistenceManager::viewSavedData(DataModule module, ostream& out) const
{
    ModuleSnapshot snapshot;
    PersistenceResult read = readSaved(module, snapshot);
    if (!read.ok) return read;

    out << "\n--- " << moduleTitle(module) << " (saved " << displayTime(snapshot.savedAt) << ", " << filePath(module) << ") ---\n";
    printSnapshot(snapshot, out);
    return PersistenceResult{true, ""};
}

PersistenceResult PersistenceManager::clearSavedData(DataModule module)
{
    string path = filePath(module), title = moduleTitle(module);
    if (!fileExists(path)) return PersistenceResult{false, "No saved data for " + title + "; nothing to clear."};
    if (std::remove(path.c_str()) != 0)
        return PersistenceResult{false, "Could not delete " + path + " (" + strerror(errno) + ")."};
    return PersistenceResult{true, "Saved data for " + title + " cleared. Active data was not changed."};
}

vector<PersistenceResult> PersistenceManager::saveAllData(KernelSession& session)
{
    vector<PersistenceResult> results;
    for (int i = 0; i < MODULE_COUNT; i++)
    {
        DataModule module = static_cast<DataModule>(i);
        if (session.hasData(module)) results.push_back(saveData(module, session));
    }
    return results;
}

vector<PersistenceResult> PersistenceManager::loadAllData(KernelSession& session)
{
    vector<PersistenceResult> results;
    for (int i = 0; i < MODULE_COUNT; i++)
    {
        DataModule module = static_cast<DataModule>(i);
        if (hasSavedData(module)) results.push_back(loadData(module, session));
    }
    return results;
}

PersistenceResult PersistenceManager::exportAll(const string& path) const
{
    vector<ModuleSnapshot> sections;
    string skipped;
    for (int i = 0; i < MODULE_COUNT; i++)
    {
        DataModule module = static_cast<DataModule>(i);
        if (!hasSavedData(module)) continue;
        ModuleSnapshot snapshot;
        if (readSaved(module, snapshot).ok) sections.push_back(snapshot);
        else skipped += string(skipped.empty() ? "" : ", ") + moduleTitle(module);
    }
    if (sections.empty()) return PersistenceResult{false, "There is no valid saved data to export."};

    PersistenceResult written = writeFile(path, serialize(sections));
    if (!written.ok) return PersistenceResult{false, "Export failed: " + written.message + "."};

    string message = "Exported " + numberText(static_cast<long>(sections.size())) + " module(s) to " + path + ".";
    if (!skipped.empty()) message += " Skipped damaged saved data for: " + skipped + ".";
    return PersistenceResult{true, message};
}

PersistenceResult PersistenceManager::readDataFile(const string& path, vector<ModuleSnapshot>& sections) const
{
    string text, error;
    if (!readText(path, text, error)) return PersistenceResult{false, "Could not read the file: " + error + "."};
    return parse(text, path, sections);
}

PersistenceResult PersistenceManager::storeSnapshot(const ModuleSnapshot& snapshot)
{
    string error, title = moduleTitle(snapshot.module);
    if (!validateSnapshot(snapshot, error)) return PersistenceResult{false, title + " was not stored: " + error + "."};
    if (!createDirectories(directory, error)) return PersistenceResult{false, title + " was not stored: " + error + "."};

    PersistenceResult written = writeFile(filePath(snapshot.module), serialize(vector<ModuleSnapshot>(1, snapshot)));
    if (!written.ok) return PersistenceResult{false, title + " was not stored: " + written.message + "."};
    return PersistenceResult{true, title + " stored as saved data (" + describeSnapshot(snapshot) + ")."};
}
