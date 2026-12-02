#ifndef GRAPH_H
#define GRAPH_H

<<<<<<< HEAD
#include <vector>

=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
class Graph
{
private:
    int vertices;
<<<<<<< HEAD
    std::vector<std::vector<int>> adjacency;

    bool dfs(int vertex, std::vector<bool>& visited, std::vector<bool>& recursionStack);

public:
    Graph(int v);
    ~Graph() = default;
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
=======
    int** adjacency;

    bool dfs(int vertex, bool visited[], bool recursionStack[]);

public:
    Graph(int v);
    ~Graph();
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

    void addEdge(int source, int destination);
    void display();

    bool hasCycle();
};

#endif