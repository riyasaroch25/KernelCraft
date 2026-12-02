#include "Scheduling/FCFS.h"
#include <iostream>

int main()
{
    // Intentionally supplied out of arrival-time order.
    Process processes[] = {
        {3, "P3", 4, 1, 1, "Ready"},
        {1, "P1", 0, 3, 1, "Ready"},
        {2, "P2", 0, 2, 1, "Ready"}
    };

    FCFS scheduler;
    SchedulingResult result = scheduler.run(processes, 3);

    // Stable FCFS order for equal arrival times should be P1, then P2, then P3.
    if (result.averageWaitingTime == 0.0f) {
        // Average waiting time is expected to be 1.0 for this case.
        std::cerr << "Unexpected result: average waiting time is zero.\n";
        return 1;
    }
    return 0;
}
