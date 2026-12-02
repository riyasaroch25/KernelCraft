#include <iostream>
#include "Stack/Stack.h"

using namespace std;

int main()
{
    Stack s;

    cout << "===== STACK DEMONSTRATION =====\n";

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Top: " << s.peek() << endl;

    cout << "Pop: " << s.pop() << endl;
    cout << "Pop: " << s.pop() << endl;
    cout << "Pop: " << s.pop() << endl;

    cout << "\nTesting Underflow:\n";
    s.pop();

    cout << "\nTesting Overflow:\n";

    for (int i = 1; i <= 101; i++)
    {
        s.push(i);
    }

    return 0;
}