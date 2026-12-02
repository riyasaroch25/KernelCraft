#include "Bridge/KernelBridge.h"

int main()
{
    KernelBridge bridge;

    bridge.addProcess(1, "P1", 0, 5, 2);
    bridge.addProcess(2, "P2", 1, 3, 1);
    bridge.addProcess(3, "P3", 2, 4, 3);

    bridge.displayProcesses();

    return 0;
}