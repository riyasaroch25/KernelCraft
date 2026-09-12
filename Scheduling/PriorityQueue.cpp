#include "PriorityQueue.h"
#include <iostream>

using namespace std;

PriorityQueue::PriorityQueue()
{
    front = nullptr;
    rear = nullptr;
}

bool PriorityQueue::isEmpty()
{
    return front == nullptr;
}

void PriorityQueue::enqueue(Process p)
{
    ProcessNode* newNode = new ProcessNode(p);

    // Empty queue
    if (front == nullptr)
    {
        front = rear = newNode;
        return;
    }

    // Higher priority than front
    if (p.priority < front->process.priority)
    {
        newNode->next = front;
        front = newNode;
        return;
    }

    // Find correct position
    ProcessNode* temp = front;

    while (temp->next != nullptr &&
           temp->next->process.priority <= p.priority)
    {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;

    if (newNode->next == nullptr)
        rear = newNode;
}

Process PriorityQueue::dequeue()
{
    if (isEmpty())
    {
        return {-1, "", 0, 0, 0, "Empty"};
    }

    ProcessNode* temp = front;

    Process p = temp->process;

    front = front->next;

    if (front == nullptr)
        rear = nullptr;

    delete temp;

    return p;
}

Process PriorityQueue::peek()
{
    if (isEmpty())
    {
        return {-1, "", 0, 0, 0, "Empty"};
    }

    return front->process;
}

void PriorityQueue::display()
{
    if (isEmpty())
    {
        cout << "Priority Queue is empty.\n";
        return;
    }

    ProcessNode* temp = front;

    cout << "\nPriority Queue: ";

    while (temp != nullptr)
    {
        cout << temp->process.name
             << "(P" << temp->process.priority << ") ";

        temp = temp->next;
    }

    cout << endl;
}