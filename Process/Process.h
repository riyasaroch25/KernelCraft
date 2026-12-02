#ifndef PROCESS_H
#define PROCESS_H

#include <string>
using namespace std;

struct Process
{
    int pid;
    string name;
    int arrivalTime;
    int burstTime;
    int priority;
    string status;
};

class ProcessNode
{
public:
    Process process;
    ProcessNode* next;

    ProcessNode(Process p);
};

class ProcessManager
{
private:
    ProcessNode* head;

public:
    ProcessManager();
    ~ProcessManager();
<<<<<<< HEAD
    ProcessManager(const ProcessManager&) = delete;
    ProcessManager& operator=(const ProcessManager&) = delete;
    
    bool insertProcess(Process p);
=======
    
    void insertProcess(Process p);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    bool deleteProcess(int pid);
    ProcessNode* searchProcess(int pid);
    void displayProcesses();
    bool updateStatus(int pid, string newStatus);
<<<<<<< HEAD

    // Read-only traversal and reset, used by the persistence layer.
    const ProcessNode* getHead() const;
    int count() const;
    void clear();
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
};

#endif