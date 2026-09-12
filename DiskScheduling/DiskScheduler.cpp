#include "DiskScheduler.h"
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

    return {totalMovement};
}

DiskResult DiskScheduler::SSTF(int requests[], int n, int head)
{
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
                {
                    minDistance = distance;
                    nearest = i;
                }
            }
        }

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