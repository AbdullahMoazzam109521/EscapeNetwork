#pragma once
#include "Graph.h"
#include "../common/IntArray.h"

// The algorithms in their textbook form. They take a graph and return a result.
// None of them uses the screen. (The step-by-step versions the player drives are the
// runners; the tests check that both give the same answers.)
//
// V = number of vertices, E = number of edges. Adjacency lists are used everywhere.
class GraphAlgorithms
{
public:
    static const int BF_OK = 0;
    static const int BF_NEGATIVE_CYCLE = 1;

    // O(V + E): order of visit, layer (number of streets from start, -1 = not reached),
    // and the edge that discovered each vertex (-1 for the start).
    static void bfs(const Graph& g, int start, IntArray& order, int* layer, int* parentEdge);
    // O(V + E): recursive DFS from start.
    static void dfs(const Graph& g, int start, IntArray& order, int* parentEdge);
    // O(V + E): component[v] = 0, 1, 2 ... ; returns the number of components.
    static int components(const Graph& g, int* component);
    // O(E alpha(V)): true when an undirected graph contains a cycle.
    static bool hasCycleUndirected(const Graph& g);

    // O((V + E) log V) with a binary heap. Returns false (and does nothing) when any
    // weight is negative. dist = Graph::INF for unreachable vertices.
    static bool dijkstra(const Graph& g, int src, int* dist, int* parentEdge);
    // O(V E). Returns BF_NEGATIVE_CYCLE when a cycle of negative total weight is
    // reachable from src; the distances are then not meaningful.
    static int bellmanFord(const Graph& g, int src, int* dist, int* parentEdge);

    // O(E log E) with Union-Find. spanning is false for a disconnected graph (the result
    // is then a minimum spanning forest). Returns the total weight.
    static int kruskal(const Graph& g, IntArray& edges, bool& spanning);
    // O(E log V) with a binary heap. Grows a tree from start; returns the total weight.
    static int prim(const Graph& g, int start, IntArray& edges);

    // O(V + E), Kahn's algorithm. Returns false when a directed cycle exists
    // (order then holds only the vertices that could be placed).
    static bool topologicalSort(const Graph& g, IntArray& order);
    // O(V + E). color[v] = 0 or 1. Returns false with the first conflicting edge.
    static bool bipartite(const Graph& g, int* color, int& conflictEdge);
    // O(V + E): DFS discovery / low-link values for an undirected graph.
    static void cuts(const Graph& g, bool* articulation, bool* bridge);
    // O(V E^2), Edmonds-Karp. flow[e] per edge, sourceSide[v] = reachable from s in the
    // final residual graph (a minimum cut). Returns the maximum flow value.
    static int maxFlow(const Graph& g, int s, int t, int* flow, bool* sourceSide);
};
