#include "LRU.h"
#include <iostream>
<<<<<<< HEAD
#include <vector>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
using namespace std;

PageReplacementResult LRU::run(int pages[], int n, int frames)
{
    if (n <= 0 || frames <= 0)
    {
        cout << "Invalid input.\n";
        return {0, 0};
    }

<<<<<<< HEAD
    vector<int> memory(frames, -1);
    vector<int> recent(frames, -1);


=======
    int memory[frames];
    int recent[frames];

    for (int i = 0; i < frames; i++)
    {
        memory[i] = -1;
        recent[i] = -1;
    }
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    int pageFaults = 0;

    cout << "\n===== LRU PAGE REPLACEMENT =====\n";

    for (int i = 0; i < n; i++)
    {
        bool found = false;
        int position = -1;

        for (int j = 0; j < frames; j++)
        {
            if (memory[j] == pages[i])
            {
                found = true;
                position = j;
                break;
            }
        }

        if (found)
        {
            recent[position] = i;
        }
        else
        {
            int replaceIndex = -1;

            for (int j = 0; j < frames; j++)
            {
                if (memory[j] == -1)
                {
                    replaceIndex = j;
                    break;
                }
            }

            if (replaceIndex == -1)
            {
                replaceIndex = 0;

                for (int j = 1; j < frames; j++)
                {
                    if (recent[j] < recent[replaceIndex])
                        replaceIndex = j;
                }
            }

            memory[replaceIndex] = pages[i];
            recent[replaceIndex] = i;

            pageFaults++;
        }

        cout << "\nPage " << pages[i] << " : ";

        for (int j = 0; j < frames; j++)
        {
            if (memory[j] == -1)
                cout << "- ";
            else
                cout << memory[j] << " ";
        }

        if (!found)
            cout << "  Fault";

        cout << endl;
    }

    cout << "\nTotal Page Faults: "
         << pageFaults << endl;

    cout << "Total Page Hits: "
         << n - pageFaults << endl;

    return {pageFaults, n - pageFaults};
}