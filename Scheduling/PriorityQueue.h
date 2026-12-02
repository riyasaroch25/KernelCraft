#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "../Process/Process.h"

class PriorityQueue
{
private:
    ProcessNode* front;
    ProcessNode* rear;

public:
    PriorityQueue();

    bool isEmpty();
    void enqueue(Process p);
    Process dequeue();
    Process peek();
    void display();
};

#endif