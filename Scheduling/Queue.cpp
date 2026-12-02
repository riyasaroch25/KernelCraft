#include "Queue.h"
#include <iostream>

using namespace std;

Queue::Queue()
{
    front = nullptr;
    rear = nullptr;
}

bool Queue::isEmpty()
{
    return front == nullptr;
}

void Queue::enqueue(Process p)
{
    ProcessNode* newNode = new ProcessNode(p);

    if (rear == nullptr)
    {
        front = rear = newNode;
        return;
    }

    rear->next = newNode;
    rear = newNode;
}

Process Queue::dequeue()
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

Process Queue::peek()
{
    if (isEmpty())
    {
        return {-1, "", 0, 0, 0, "Empty"};
    }

    return front->process;
}

void Queue::display()
{
    if (isEmpty())
    {
        cout << "Queue is empty.\n";
        return;
    }

    ProcessNode* temp = front;

    cout << "\nQueue: ";

    while (temp != nullptr)
    {
        cout << temp->process.name << " ";

        temp = temp->next;
    }

    cout << endl;
}