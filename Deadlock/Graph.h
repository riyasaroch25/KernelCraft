#ifndef GRAPH_H
#define GRAPH_H

class Graph
{
private:
    int vertices;
    int** adjacency;

    bool dfs(int vertex, bool visited[], bool recursionStack[]);

public:
    Graph(int v);
    ~Graph();

    void addEdge(int source, int destination);
    void display();

    bool hasCycle();
};

#endif