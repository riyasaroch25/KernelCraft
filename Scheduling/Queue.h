#ifndef QUEUE_H
#define QUEUE_H

#include "../Process/Process.h"

class Queue
{
private:
    ProcessNode* front;
    ProcessNode* rear;

public:
    Queue();

    bool isEmpty();
    void enqueue(Process p);
    Process dequeue();
    Process peek();
    void display();
};

#endif