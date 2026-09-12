#include "Stack.h"
#include <iostream>
using namespace std;

Stack::Stack()
{
    top = -1;
}

bool Stack::isEmpty()
{
    return top == -1;
}

bool Stack::isFull()
{
    return top == 99;
}

void Stack::push(int value)
{
    if (isFull())
    {
        cout << "Stack Overflow!" << endl;
        return;
    }

    arr[++top] = value;
}

int Stack::pop()
{
    if (isEmpty())
    {
        cout << "Stack Underflow!" << endl;
        return -1;
    }

    return arr[top--];
}

int Stack::peek()
{
    if (isEmpty())
    {
        cout << "Stack is Empty!" << endl;
        return -1;
    }

    return arr[top];
}