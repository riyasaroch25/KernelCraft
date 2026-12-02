#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

class Graph
{
private:
    int vertices;
    std::vector<std::vector<int>> adjacency;

    bool dfs(int vertex, std::vector<bool>& visited, std::vector<bool>& recursionStack);

public:
    Graph(int v);
    ~Graph() = default;
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    void addEdge(int source, int destination);
    void display();

    bool hasCycle();
};

#endif