#pragma once
#include <string>
#include "Graph.h"
#include "../common/IntArray.h"

// Independent validation of algorithm results.
// Nothing here calls the game algorithms. Every check either tests an invariant of the
// result itself (for example "for every edge u -> v, u comes before v") or recomputes the
// answer with a different, slower method (Floyd-Warshall, brute force over all subsets,
// remove-and-recount). It does not use SFML or any screen code.
class Validator
{
public:
    // ---- traversal
    static bool checkTraversal(const Graph& g, int start, const IntArray& order, const int* parentEdge, std::string& why);
    static bool checkBfsLayers(const Graph& g, int start, const IntArray& order, const int* layer, std::string& why);
    static bool checkDfsTree(const Graph& g, int start, const IntArray& order, const int* parentEdge, std::string& why);

    // ---- shortest paths
    // dist[v] for every vertex (Graph::INF = unreachable), parentEdge[v] = edge used to reach v
    static bool checkShortestPaths(const Graph& g, int src, const int* dist, const int* parentEdge, std::string& why);
    static bool checkBellmanFord(const Graph& g, int src, const int* dist, bool negativeCycleReported, std::string& why);
    // Floyd-Warshall oracle. Returns true when a negative cycle is reachable from src.
    static bool floydDistances(const Graph& g, int src, int* dist);
    static bool checkPath(const Graph& g, const IntArray& vertices, int expectedCost, std::string& why);

    // ---- spanning trees
    static bool checkSpanningTree(const Graph& g, const IntArray& edges, std::string& why);
    static int treeWeight(const Graph& g, const IntArray& edges);
    // minimum spanning weight by trying every subset of edges (only for E <= 20)
    static int bruteForceMstWeight(const Graph& g);

    // ---- order and colouring
    static bool checkTopologicalOrder(const Graph& g, const IntArray& order, std::string& why);
    static bool hasDirectedCycle(const Graph& g);
    static bool checkBipartite(const Graph& g, const int* color, std::string& why);
    static bool isBipartiteOracle(const Graph& g);

    // ---- cut vertices and bridges (remove and recount)
    static int componentCount(const Graph& g, int skipVertex, int skipEdge);
    static bool isCutVertex(const Graph& g, int v);
    static bool isBridgeEdge(const Graph& g, int e);
    static bool checkCuts(const Graph& g, const bool* cutVertex, const bool* bridge, std::string& why);

    // ---- maximum flow
    static bool checkFlow(const Graph& g, int s, int t, const int* flow, int value, const bool* sourceSide, std::string& why);
    static int bruteForceMinCut(const Graph& g, int s, int t);
};
