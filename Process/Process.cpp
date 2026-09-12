#include "Process.h"
#include <iostream>

using namespace std;

// ProcessNode constructor
ProcessNode::ProcessNode(Process p)
{
    process = p;
    next = nullptr;
}

// ProcessManager constructor
ProcessManager::ProcessManager()
{
    head = nullptr;
}

ProcessManager::~ProcessManager()
{
    ProcessNode* temp;

    while (head != nullptr)
    {
        temp = head;
        head = head->next;
        delete temp;
    }
}

// Insert process
void ProcessManager::insertProcess(Process p)
{
    ProcessNode* newNode = new ProcessNode(p);

    if (head == nullptr)
    {
        head = newNode;
        return;
    }

    ProcessNode* temp = head;

    while (temp->next != nullptr)
    {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Search process by PID
ProcessNode* ProcessManager::searchProcess(int pid)
{
    ProcessNode* temp = head;

    while (temp != nullptr)
    {
        if (temp->process.pid == pid)
            return temp;

        temp = temp->next;
    }

    return nullptr;
}

// Delete process by PID
bool ProcessManager::deleteProcess(int pid)
{
    if (head == nullptr)
        return false;

    // Delete first node
    if (head->process.pid == pid)
    {
        ProcessNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    ProcessNode* current = head;

    while (current->next != nullptr)
    {
        if (current->next->process.pid == pid)
        {
            ProcessNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            return true;
        }

        current = current->next;
    }

    return false;
}

// Display all processes
void ProcessManager::displayProcesses()
{
    if (head == nullptr)
    {
        cout << "No processes available.\n";
        return;
    }

    ProcessNode* temp = head;

    cout << "\nPID\tName\tAT\tBT\tPriority\tStatus\n";
    cout << "----------------------------------------------------------\n";

    while (temp != nullptr)
    {
        cout << temp->process.pid << "\t"
             << temp->process.name << "\t"
             << temp->process.arrivalTime << "\t"
             << temp->process.burstTime << "\t"
             << temp->process.priority << "\t\t"
             << temp->process.status << endl;

        temp = temp->next;
    }
}

// Update process status
bool ProcessManager::updateStatus(int pid, string newStatus)
{
    ProcessNode* node = searchProcess(pid);

    if (node == nullptr)
        return false;

    node->process.status = newStatus;
    return true;
}