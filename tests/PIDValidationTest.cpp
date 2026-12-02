#include "Process/Process.h"
#include <cassert>

int main()
{
    ProcessManager manager;
    Process first{7, "P1", 0, 4, 1, "Ready"};
    Process duplicate{7, "P2", 1, 3, 2, "Ready"};
    Process second{8, "P2", 1, 3, 2, "Ready"};
    Process negative{-1, "Bad", 0, 2, 1, "Ready"};

    assert(manager.insertProcess(first));
    assert(!manager.insertProcess(duplicate));
    assert(manager.insertProcess(second));
    assert(!manager.insertProcess(negative));
    assert(manager.searchProcess(7) != nullptr);
    assert(manager.searchProcess(8) != nullptr);
    return 0;
}
