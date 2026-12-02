#include <iostream>
#include "Stack/Stack.h"

using namespace std;

int main()
{
    Stack s;

    cout << "Empty: " << s.isEmpty() << endl;

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Top: " << s.peek() << endl;

    cout << "Pop: " << s.pop() << endl;
    cout << "Pop: " << s.pop() << endl;
    cout << "Pop: " << s.pop() << endl;

    cout << "Pop: " << s.pop() << endl;

    return 0;
}