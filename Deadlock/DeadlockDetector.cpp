#include "DeadlockDetector.h"
#include "Graph.h"

#include <iostream>
using namespace std;

void DeadlockDetector::run(
    int processes,
    int edges[][2],
    int edgeCount)
{
    if (processes <= 0 || edgeCount < 0)
    {
        cout << "Invalid input.\n";
        return;
    }

<<<<<<< HEAD
    if (edges == nullptr && edgeCount > 0)
    {
        cout << "Invalid edge list.\n";
        return;
    }

    for (int i = 0; i < edgeCount; ++i)
    {
        if (edges[i][0] < 0 || edges[i][0] >= processes ||
            edges[i][1] < 0 || edges[i][1] >= processes)
        {
            cout << "Invalid edge " << i + 1
                 << ": vertex IDs must be between 0 and " << processes - 1 << ".\n";
            return;
        }
    }

    Graph graph(processes);

    for (int i = 0; i < edgeCount; i++)
        graph.addEdge(edges[i][0], edges[i][1]);
=======
    Graph graph(processes);

    for (int i = 0; i < edgeCount; i++)
    {
        graph.addEdge(edges[i][0], edges[i][1]);
    }
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    cout << "\n===== DEADLOCK DETECTION =====\n";

    graph.display();

    if (graph.hasCycle())
        cout << "\nDeadlock detected.\n";
    else
        cout << "\nNo deadlock detected.\n";
}