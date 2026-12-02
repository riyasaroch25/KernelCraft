#include "FIFO.h"
#include <iostream>
<<<<<<< HEAD
#include <vector>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
using namespace std;

PageReplacementResult FIFO::run(int pages[], int n, int frames)
{
    if (n <= 0 || frames <= 0)
    {
        cout << "Invalid input.\n";
        return {0, 0};
    }

<<<<<<< HEAD
    vector<int> memory(frames, -1);


=======
    int memory[frames];

    for (int i = 0; i < frames; i++)
        memory[i] = -1;
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    int pointer = 0;
    int pageFaults = 0;

    cout << "\n===== FIFO PAGE REPLACEMENT =====\n";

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
            memory[pointer] = pages[i];

            pointer = (pointer + 1) % frames;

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