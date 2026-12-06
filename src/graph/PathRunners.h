#pragma once
#include "AlgoRunner.h"
#include "../common/IntArray.h"

// Dijkstra. The player picks the unsettled vertex with the smallest tentative distance;
// the runner then relaxes its edges. Rejects graphs with a negative weight.
class DijkstraRunner : public AlgoRunner
{
private:
    int source;
    int dist[Graph::MAX_V];
    int parents[Graph::MAX_V];
    bool settled[Graph::MAX_V];

    int smallestTentative() const;

public:
    DijkstraRunner(const Graph* g, int sourceVertex);

    std::string title() const;
    std::string prompt() const;
    void restart();
    int inputMask() const;
    bool isLegal(int kind, int id) const;
    void apply(int kind, int id);
    void canonical(int& kind, int& id) const;
    int panelLines() const;
    std::string panelLine(int i) const;
    std::string vertexTag(int v) const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    int distance(int v) const;
    int parentEdgeOf(int v) const;
    bool isSettled(int v) const;
    // fills vertices with the path source ... target (empty when unreachable)
    void pathTo(int target, IntArray& vertices) const;
};

// Bellman-Ford with edge-relaxation passes. In each pass the player clicks every edge
// that currently improves a distance, then presses "End pass". After V-1 passes an edge
// that still improves proves a negative cycle reachable from the source.
// The algorithm keeps the real (possibly negative) weights.
class BellmanFordRunner : public AlgoRunner
{
private:
    int source;
    int dist[Graph::MAX_V];
    int parents[Graph::MAX_V];
    bool processed[Graph::MAX_E];
    int pass;
    int changedInPass;
    bool negativeCycle;
    int witnessEdge;

    // can edge e improve a distance right now? tail/head give the direction that improves
    bool improves(int e, int& tail, int& head) const;
    bool anyImprovingLeft() const;

public:
    BellmanFordRunner(const Graph* g, int sourceVertex);

    std::string title() const;
    std::string prompt() const;
    void restart();
    int inputMask() const;
    bool isLegal(int kind, int id) const;
    void apply(int kind, int id);
    void canonical(int& kind, int& id) const;
    int panelLines() const;
    std::string panelLine(int i) const;
    std::string vertexTag(int v) const;
    int answerCount() const;
    int answerValue(int i) const;
    std::string answerLabel(int i) const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    int distance(int v) const;
    int parentEdgeOf(int v) const;
    bool foundNegativeCycle() const;
    int currentPass() const;
};

// The escape itself: the player walks from the start to the target along streets.
// Every street costs heat equal to its travel cost.
class RouteRunner : public AlgoRunner
{
private:
    int start;
    int target;
    int current;
    int cost;
    int heatLast;
    IntArray walked;

public:
    RouteRunner(const Graph* g, int startVertex, int targetVertex);

    std::string title() const;
    std::string prompt() const;
    void restart();
    int inputMask() const;
    bool isLegal(int kind, int id) const;
    void apply(int kind, int id);
    void canonical(int& kind, int& id) const;
    int panelLines() const;
    std::string panelLine(int i) const;
    int lastHeat() const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    int routeCost() const;
    int position() const;
    const IntArray& route() const;
    // cost of the best route from -> to (Graph::INF when there is none)
    static int bestCost(const Graph* g, int from, int to);
};
