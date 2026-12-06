#pragma once
#include "Graph.h"

// Union-Find (disjoint sets) with path compression and union by rank.
// find and unite take almost constant time (inverse Ackermann).
class UnionFind
{
private:
    int parent[Graph::MAX_V];
    int rank_[Graph::MAX_V];
    int size_;
    int sets;

public:
    UnionFind(int n);

    void reset(int n);
    int find(int v);
    // Joins the sets of a and b. Returns false when they were already one set.
    bool unite(int a, int b);
    bool sameSet(int a, int b);
    int setCount() const;
};
