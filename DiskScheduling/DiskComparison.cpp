#include "DiskComparison.h"
#include <iostream>

using namespace std;

void DiskComparison::compare(int requests[], int n, int head,
                             int diskSize, int direction)
{
    DiskScheduler disk;

    DiskResult fcfs = disk.FCFS(requests, n, head);
    DiskResult sstf = disk.SSTF(requests, n, head);
    DiskResult scan = disk.SCAN(requests, n, head,
                                diskSize, direction);
    DiskResult cscan = disk.CSCAN(requests, n, head,
                                  diskSize, direction);

    cout << "\n===== DISK SCHEDULING COMPARISON =====\n";

    cout << "FCFS   : "
         << fcfs.totalHeadMovement << endl;

    cout << "SSTF   : "
         << sstf.totalHeadMovement << endl;

    cout << "SCAN   : "
         << scan.totalHeadMovement << endl;

    cout << "C-SCAN : "
         << cscan.totalHeadMovement << endl;
}