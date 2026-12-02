#include "DiskScheduler.h"
<<<<<<< HEAD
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
=======
#include <iostream>
#include <cstdlib>

using namespace std;

DiskResult DiskScheduler::FCFS(int requests[], int n, int head)
{
    int totalMovement = 0;
    int currentHead = head;

    cout << "\n===== DISK FCFS =====\n";
    cout << "Service Order: " << currentHead;

    for (int i = 0; i < n; i++)
    {
        totalMovement += abs(requests[i] - currentHead);
        currentHead = requests[i];

        cout << " -> " << currentHead;
    }

    cout << "\nTotal Head Movement: " << totalMovement << endl;

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    return {totalMovement};
}

DiskResult DiskScheduler::SSTF(int requests[], int n, int head)
{
<<<<<<< HEAD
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
=======
    int visited[100] = {0};
    int totalMovement = 0;
    int currentHead = head;

    cout << "\n===== DISK SSTF =====\n";
    cout << "Service Order: " << currentHead;

    for (int count = 0; count < n; count++)
    {
        int nearest = -1;
        int minDistance = 999999;

        for (int i = 0; i < n; i++)
        {
            if (visited[i] == 0)
            {
                int distance = abs(requests[i] - currentHead);

                if (distance < minDistance)
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
                {
                    minDistance = distance;
                    nearest = i;
                }
            }
        }
<<<<<<< HEAD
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
=======

        visited[nearest] = 1;

        totalMovement += minDistance;
        currentHead = requests[nearest];

        cout << " -> " << currentHead;
    }

    cout << "\nTotal Head Movement: " << totalMovement << endl;

    return {totalMovement};
}

DiskResult DiskScheduler::SCAN(int requests[], int n, int head,
                               int diskSize, int direction)
{
    int temp[100];

    for (int i = 0; i < n; i++)
        temp[i] = requests[i];

    // Sort requests manually
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (temp[i] > temp[j])
            {
                int swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }

    int totalMovement = 0;
    int currentHead = head;

    cout << "\n===== DISK SCAN =====\n";
    cout << "Service Order: " << currentHead;

    if (direction == 0)
    {
        // Move left
        for (int i = n - 1; i >= 0; i--)
        {
            if (temp[i] < head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }

        // Go to left boundary
        if (currentHead != 0)
        {
            totalMovement += currentHead;
            currentHead = 0;

            cout << " -> " << currentHead;
        }

        // Move right
        for (int i = 0; i < n; i++)
        {
            if (temp[i] > head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }
    }
    else
    {
        // Move right
        for (int i = 0; i < n; i++)
        {
            if (temp[i] > head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }

        // Go to right boundary
        if (currentHead != diskSize - 1)
        {
            totalMovement += (diskSize - 1) - currentHead;
            currentHead = diskSize - 1;

            cout << " -> " << currentHead;
        }

        // Move left
        for (int i = n - 1; i >= 0; i--)
        {
            if (temp[i] < head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }
    }

    cout << "\nTotal Head Movement: "
         << totalMovement << endl;

    return {totalMovement};
}

DiskResult DiskScheduler::CSCAN(int requests[], int n, int head,
                                int diskSize, int direction)
{
    int temp[100];

    for (int i = 0; i < n; i++)
        temp[i] = requests[i];

    // Manual sorting
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (temp[i] > temp[j])
            {
                int swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }

    int totalMovement = 0;
    int currentHead = head;

    cout << "\n===== DISK C-SCAN =====\n";
    cout << "Service Order: " << currentHead;

    if (direction == 1)
    {
        // Move right
        for (int i = 0; i < n; i++)
        {
            if (temp[i] > head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }

        // Move to right boundary
        if (currentHead != diskSize - 1)
        {
            totalMovement += (diskSize - 1) - currentHead;
            currentHead = diskSize - 1;

            cout << " -> " << currentHead;
        }

        // Jump to left boundary
        if (currentHead != 0)
        {
            totalMovement += currentHead;
            currentHead = 0;

            cout << " -> " << currentHead;
        }

        // Continue moving right
        for (int i = 0; i < n; i++)
        {
            if (temp[i] < head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }
    }
    else
    {
        // Move left
        for (int i = n - 1; i >= 0; i--)
        {
            if (temp[i] < head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }

        // Move to left boundary
        if (currentHead != 0)
        {
            totalMovement += currentHead;
            currentHead = 0;

            cout << " -> " << currentHead;
        }

        // Jump to right boundary
        if (currentHead != diskSize - 1)
        {
            totalMovement += diskSize - 1;
            currentHead = diskSize - 1;

            cout << " -> " << currentHead;
        }

        // Continue moving left
        for (int i = n - 1; i >= 0; i--)
        {
            if (temp[i] > head)
            {
                totalMovement += abs(temp[i] - currentHead);
                currentHead = temp[i];

                cout << " -> " << currentHead;
            }
        }
    }

    cout << "\nTotal Head Movement: "
         << totalMovement << endl;

    return {totalMovement};
}
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
