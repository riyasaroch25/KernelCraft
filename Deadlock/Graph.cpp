#include "Graph.h"
#include <iostream>
using namespace std;

Graph::Graph(int v)
{
    vertices = v;

    adjacency = new int*[vertices];

    for (int i = 0; i < vertices; i++)
    {
        adjacency[i] = new int[vertices];

        for (int j = 0; j < vertices; j++)
            adjacency[i][j] = 0;
    }
}

Graph::~Graph()
{
    for (int i = 0; i < vertices; i++)
        delete[] adjacency[i];

    delete[] adjacency;
}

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
bool Graph::dfs(int vertex, bool visited[], bool recursionStack[])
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
    bool visited[vertices] = {false};
    bool recursionStack[vertices] = {false};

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