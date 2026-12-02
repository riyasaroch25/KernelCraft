#include "Optimal.h"
#include <iostream>
<<<<<<< HEAD
#include <vector>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
using namespace std;

PageReplacementResult Optimal::run(int pages[], int n, int frames)
{
    if (n <= 0 || frames <= 0)
    {
        cout << "Invalid input.\n";
        return{0, 0};
    }

<<<<<<< HEAD
    vector<int> memory(frames, -1);


=======
    int memory[frames];

    for (int i = 0; i < frames; i++)
        memory[i] = -1;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    int pageFaults = 0;

    cout << "\n===== OPTIMAL PAGE REPLACEMENT =====\n";

    for (int i = 0; i < n; i++)
    {
        bool found = false;

        for (int j = 0; j < frames; j++)
        {
            if (memory[j] == pages[i])
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            int replaceIndex = -1;

            // Find an empty frame first
            for (int j = 0; j < frames; j++)
            {
                if (memory[j] == -1)
                {
                    replaceIndex = j;
                    break;
                }
            }

            // If all frames are full, find the page
            // used farthest in the future
            if (replaceIndex == -1)
            {
                int farthest = -1;

                for (int j = 0; j < frames; j++)
                {
                    int nextUse = -1;

                    for (int k = i + 1; k < n; k++)
                    {
                        if (pages[k] == memory[j])
                        {
                            nextUse = k;
                            break;
                        }
                    }

                    // Page is never used again
                    if (nextUse == -1)
                    {
                        replaceIndex = j;
                        break;
                    }

                    if (nextUse > farthest)
                    {
                        farthest = nextUse;
                        replaceIndex = j;
                    }
                }
            }

            memory[replaceIndex] = pages[i];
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