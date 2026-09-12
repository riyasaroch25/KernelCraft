#include "CircularQueue.h"
#include <iostream>
using namespace std;

CircularQueue::CircularQueue()
{
    front = nullptr;
    rear = nullptr;
}

bool CircularQueue::isEmpty()
{
    return front == nullptr;
}

void CircularQueue::enqueue(Process p)
{
    ProcessNode* newNode = new ProcessNode(p);

    if (front == nullptr)
    {
        front = rear = newNode;
        rear->next = front;
        return;
    }

    newNode->next = front;
    rear->next = newNode;
    rear = newNode;
}

Process CircularQueue::dequeue()
{
    if (isEmpty())
    {
        return {-1, "", 0, 0, 0, "Empty"};
    }

    Process p = front->process;

    if (front == rear)
    {
        delete front;
        front = rear = nullptr;
        return p;
    }

    ProcessNode* temp = front;
    front = front->next;
    rear->next = front;

    delete temp;

    return p;
}

Process CircularQueue::peek()
{
    if (isEmpty())
    {
        return {-1, "", 0, 0, 0, "Empty"};
    }

    return front->process;
}

void CircularQueue::display()
{
    if (isEmpty())
    {
        cout << "Circular Queue is empty.\n";
        return;
    }

    ProcessNode* temp = front;

    cout << "\nCircular Queue: ";

    do
    {
        cout << temp->process.name << " ";
        temp = temp->next;
    }
    while (temp != front);

    cout << endl;
}