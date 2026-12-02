#include "Graph.h"
#include <iostream>
#include <vector>
using namespace std;

Graph::Graph(int v) : vertices(v), adjacency(v, vector<int>(v, 0)) {}

void Graph::addEdge(int source, int destination)
{
    if (source < 0 || source >= vertices ||
        destination < 0 || destination >= vertices)
    {
        cout << "Invalid vertex.\n";
        return;
    }

    adjacency[source][destination] = 1;
}

void Graph::display()
{
    cout << "\n===== GRAPH =====\n";

    for (int i = 0; i < vertices; i++)
    {
        cout << i << " -> ";

        for (int j = 0; j < vertices; j++)
        {
            if (adjacency[i][j] == 1)
                cout << j << " ";
        }

        cout << endl;
    }
}
bool Graph::dfs(int vertex, vector<bool>& visited, vector<bool>& recursionStack)
{
    visited[vertex] = true;
    recursionStack[vertex] = true;

    for (int i = 0; i < vertices; i++)
    {
        if (adjacency[vertex][i] == 1)
        {
            if (!visited[i])
            {
                if (dfs(i, visited, recursionStack))
                    return true;
            }
            else if (recursionStack[i])
            {
                return true;
            }
        }
    }

    recursionStack[vertex] = false;

    return false;
}

bool Graph::hasCycle()
{
    vector<bool> visited(vertices, false);
    vector<bool> recursionStack(vertices, false);

    for (int i = 0; i < vertices; i++)
    {
        if (!visited[i])
        {
            if (dfs(i, visited, recursionStack))
                return true;
        }
    }

    return false;
}