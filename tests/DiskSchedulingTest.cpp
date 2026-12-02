#include "../DiskScheduling/DiskScheduler.h"
#include <cassert>
#include <iostream>

int main()
{
    DiskScheduler scheduler;
    int requests[] = {98, 183, 37, 122, 14, 124, 65, 67};
    auto fcfs = scheduler.FCFS(requests, 8, 53);
    assert(fcfs.totalHeadMovement == 640);
    auto sstf = scheduler.SSTF(requests, 8, 53);
    assert(sstf.totalHeadMovement == 236);
    auto scan = scheduler.SCAN(requests, 8, 53, 200, 1);
    assert(scan.totalHeadMovement == 331);
    auto cscan = scheduler.CSCAN(requests, 8, 53, 200, 1);
    assert(cscan.totalHeadMovement == 382);

    int edgeRequests[] = {0, 53, 199};
    auto edgeScan = scheduler.SCAN(edgeRequests, 3, 53, 200, 1);
    assert(edgeScan.totalHeadMovement == 345);
    std::cout << "Disk scheduling tests passed.\n";
}
