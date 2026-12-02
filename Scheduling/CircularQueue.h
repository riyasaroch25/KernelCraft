#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include "../Process/Process.h"

class CircularQueue
{
private:
    ProcessNode* front;
    ProcessNode* rear;

public:
    CircularQueue();

    bool isEmpty();

    void enqueue(Process p);
    Process dequeue();
    Process peek();
    void display();
};

#endif