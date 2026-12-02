#include "DiskScheduler.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

namespace
{
bool validInput(int requests[], int n, int head, int diskSize, int direction,
                bool needsDiskSize)
{
    if (requests == nullptr || n <= 0 || head < 0)
        return false;
    if (needsDiskSize && (diskSize <= 0 || head >= diskSize))
        return false;
    if (direction != 0 && direction != 1)
        return false;
    if (needsDiskSize)
    {
        for (int i = 0; i < n; ++i)
            if (requests[i] < 0 || requests[i] >= diskSize)
                return false;
    }
    return true;
}

void moveTo(int target, int &currentHead, int &totalMovement)
{
    totalMovement += abs(target - currentHead);
    currentHead = target;
    cout << " -> " << currentHead;
}

vector<int> sortedRequests(int requests[], int n)
{
    vector<int> result(requests, requests + n);
    sort(result.begin(), result.end());
    return result;
}
}

DiskResult DiskScheduler::FCFS(int requests[], int n, int head)
{
    if (requests == nullptr || n <= 0 || head < 0)
    {
        cout << "Invalid disk scheduling input.\n";
        return {0};
    }
    int totalMovement = 0, currentHead = head;
    cout << "\n===== DISK FCFS =====\nService Order: " << currentHead;
    for (int i = 0; i < n; ++i)
        moveTo(requests[i], currentHead, totalMovement);
    cout << "\nTotal Head Movement: " << totalMovement << endl;
    return {totalMovement};
}

DiskResult DiskScheduler::SSTF(int requests[], int n, int head)
{
    if (requests == nullptr || n <= 0 || head < 0)
    {
        cout << "Invalid disk scheduling input.\n";
        return {0};
    }
    vector<bool> visited(n, false);
    int totalMovement = 0, currentHead = head;
    cout << "\n===== DISK SSTF =====\nService Order: " << currentHead;
    for (int count = 0; count < n; ++count)
    {
        int nearest = -1;
        long long minDistance = -1;
        for (int i = 0; i < n; ++i)
        {
            if (!visited[i])
            {
                long long distance = llabs(static_cast<long long>(requests[i]) - currentHead);
                if (nearest == -1 || distance < minDistance)
                {
                    minDistance = distance;
                    nearest = i;
                }
            }
        }
        visited[nearest] = true;
        totalMovement += static_cast<int>(minDistance);
        currentHead = requests[nearest];
        cout << " -> " << currentHead;
    }
    cout << "\nTotal Head Movement: " << totalMovement << endl;
    return {totalMovement};
}

DiskResult DiskScheduler::SCAN(int requests[], int n, int head, int diskSize, int direction)
{
    if (!validInput(requests, n, head, diskSize, direction, true))
    {
        cout << "Invalid disk scheduling input. Check disk size, head, direction, and request positions.\n";
        return {0};
    }
    vector<int> sorted = sortedRequests(requests, n);
    int totalMovement = 0, currentHead = head;
    cout << "\n===== DISK SCAN =====\nService Order: " << currentHead;

    if (direction == 0) // Left first
    {
        for (auto it = sorted.rbegin(); it != sorted.rend(); ++it)
            if (*it <= head) moveTo(*it, currentHead, totalMovement);
        if (currentHead != 0) moveTo(0, currentHead, totalMovement);
        for (int request : sorted)
            if (request > head) moveTo(request, currentHead, totalMovement);
    }
    else // Right first
    {
        for (int request : sorted)
            if (request >= head) moveTo(request, currentHead, totalMovement);
        if (currentHead != diskSize - 1) moveTo(diskSize - 1, currentHead, totalMovement);
        for (auto it = sorted.rbegin(); it != sorted.rend(); ++it)
            if (*it < head) moveTo(*it, currentHead, totalMovement);
    }
    cout << "\nTotal Head Movement: " << totalMovement << endl;
    return {totalMovement};
}

DiskResult DiskScheduler::CSCAN(int requests[], int n, int head, int diskSize, int direction)
{
    if (!validInput(requests, n, head, diskSize, direction, true))
    {
        cout << "Invalid disk scheduling input. Check disk size, head, direction, and request positions.\n";
        return {0};
    }
    vector<int> sorted = sortedRequests(requests, n);
    int totalMovement = 0, currentHead = head;
    cout << "\n===== DISK C-SCAN =====\nService Order: " << currentHead;

    if (direction == 1) // Right first, then wrap to left boundary
    {
        for (int request : sorted)
            if (request >= head) moveTo(request, currentHead, totalMovement);
        if (currentHead != diskSize - 1) moveTo(diskSize - 1, currentHead, totalMovement);
        if (currentHead != 0) moveTo(0, currentHead, totalMovement);
        for (int request : sorted)
            if (request < head) moveTo(request, currentHead, totalMovement);
    }
    else // Left first, then wrap to right boundary
    {
        for (auto it = sorted.rbegin(); it != sorted.rend(); ++it)
            if (*it <= head) moveTo(*it, currentHead, totalMovement);
        if (currentHead != 0) moveTo(0, currentHead, totalMovement);
        if (currentHead != diskSize - 1) moveTo(diskSize - 1, currentHead, totalMovement);
        for (auto it = sorted.rbegin(); it != sorted.rend(); ++it)
            if (*it > head) moveTo(*it, currentHead, totalMovement);
    }
    cout << "\nTotal Head Movement: " << totalMovement << endl;
    return {totalMovement};
}
