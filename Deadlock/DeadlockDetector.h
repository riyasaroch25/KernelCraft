#ifndef DEADLOCK_DETECTOR_H
#define DEADLOCK_DETECTOR_H

class DeadlockDetector
{
public:
    void run(int processes, int edges[][2], int edgeCount);
};

#endif