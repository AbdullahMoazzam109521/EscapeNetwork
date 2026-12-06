#pragma once
#include <string>
#include "../common/IntArray.h"

// The graph used by every mission: districts are vertices, streets are edges.
// Vertex = { id, label, x, y }   Edge = { id, from, to, weight, capacity, directed }
// Graph  = { vertices, edges, adjacency lists of edge ids }.
// Ids are stable integers (0, 1, 2 ...). Undirected edges are stored in the lists
// of both end points; directed edges only in the list of their tail.
class Graph
{
public:
    static const int MAX_V = 12;
    static const int MAX_E = 24;
    static const int INF = 1000000000;

private:
    std::string labels[MAX_V];
    int xs[MAX_V];
    int ys[MAX_V];
    int vCount;

    int fromV[MAX_E];
    int toV[MAX_E];
    int weights[MAX_E];
    int capacities[MAX_E];
    bool directedFlag[MAX_E];
    int eCount;

    IntArray adj[MAX_V];

    void sortAdjacency(int v);

public:
    Graph();
    Graph(const Graph& other);
    Graph& operator=(const Graph& other);

    void clear();
    int addVertex(const std::string& label, int x, int y);
    // Returns the new edge id, or -1 when the ends are wrong, equal, or the graph is full.
    int addEdge(int from, int to, int weight, int capacity, bool directed);
    // Sorts every adjacency list by (other end, edge id) so all algorithms are repeatable.
    void finish();

    int vertexCount() const;
    int edgeCount() const;
    const std::string& label(int v) const;
    int x(int v) const;
    int y(int v) const;
    int edgeFrom(int e) const;
    int edgeTo(int e) const;
    int edgeWeight(int e) const;
    int edgeCapacity(int e) const;
    bool edgeDirected(int e) const;

    int otherEnd(int e, int v) const;
    int adjCount(int v) const;
    int adjEdge(int v, int i) const;

    // undirected: number of streets touching v. directed: out-degree + in-degree.
    int degree(int v) const;
    int outDegree(int v) const;
    int inDegree(int v) const;

    bool isDirected() const;
    bool hasNegativeWeight() const;
    // first edge that lets you travel a -> b (respecting direction), or -1
    int edgeBetween(int a, int b) const;
    // adjacency matrix entry: 1 if you can travel a -> b along one street, else 0
    int matrixEntry(int a, int b) const;

    // text for the "three representations" mission and the state panel
    std::string adjacencyListLine(int v) const;
    std::string matrixHeader() const;
    std::string matrixRow(int v) const;
    std::string edgeListLine(int e) const;
};
