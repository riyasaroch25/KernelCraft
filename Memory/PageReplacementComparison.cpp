#include "PageReplacementComparison.h"

#include "FIFO.h"
#include "LRU.h"
#include "Optimal.h"

#include <iostream>
using namespace std;

void PageReplacementComparison::compare(
    int pages[], int n, int frames)
{
    FIFO fifo;
    LRU lru;
    Optimal optimal;

    PageReplacementResult fifoResult =
        fifo.run(pages, n, frames);

    PageReplacementResult lruResult =
        lru.run(pages, n, frames);

    PageReplacementResult optimalResult =
        optimal.run(pages, n, frames);

    cout << "\n\n========================================\n";
    cout << "      PAGE REPLACEMENT COMPARISON\n";
    cout << "========================================\n";

    cout << "\nAlgorithm\tFaults\tHits\n";
    cout << "----------------------------------------\n";

    cout << "FIFO\t\t"
         << fifoResult.pageFaults << "\t"
         << fifoResult.pageHits << endl;

    cout << "LRU\t\t"
         << lruResult.pageFaults << "\t"
         << lruResult.pageHits << endl;

    cout << "Optimal\t\t"
         << optimalResult.pageFaults << "\t"
         << optimalResult.pageHits << endl;
}