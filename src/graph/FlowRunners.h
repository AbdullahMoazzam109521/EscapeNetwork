#pragma once
#include "AlgoRunner.h"
#include "../common/IntArray.h"

// Edmonds-Karp maximum flow. The player builds an augmenting path from the source one
// vertex at a time. A step is legal when the street has residual capacity (forward room,
// or backward flow that can be cancelled) AND it stays on a shortest path to the sink, which
// is what makes the method Edmonds-Karp (BFS paths). The tag "d=k" is the number of
// residual streets still needed to reach the sink. When the sink is reached the bottleneck
// is pushed automatically. When no augmenting path is left, the player presses
// "No path left": the vertices still reachable from the source form the minimum cut.
class FlowRunner : public AlgoRunner
{
private:
    int source;
    int sink;
    int flow[Graph::MAX_E];
    int distToSink[Graph::MAX_V];
    IntArray path;
    int totalFlow;
    int augmentations;
    int lastBottleneck;
    bool sourceSide[Graph::MAX_V];
    bool cutKnown;

    int residual(int u, int v) const;
    void computeDistances();
    void pushAlong(int u, int v, int amount);
    void augment();
    void showPath();
    void finish();

public:
    FlowRunner(const Graph* g, int sourceVertex, int sinkVertex);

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
    std::string edgeTag(int e) const;
    int answerCount() const;
    int answerValue(int i) const;
    std::string answerLabel(int i) const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    int flowValue() const;
    int flowOn(int e) const;
    int cutCapacity() const;
    bool inSourceSide(int v) const;
    int pathsUsed() const;
};

// Mission 5.1, second half. After the DFS the player marks every weak point: each
// articulation point (vertex) and each bridge (street). A click is legal only when the
// removal really splits the map into more pieces (checked by remove-and-recount).
class CutSelectRunner : public AlgoRunner
{
private:
    bool isCritVertex[Graph::MAX_V];
    bool isCritEdge[Graph::MAX_E];
    bool marked[Graph::MAX_V];
    bool markedEdge[Graph::MAX_E];
    int needVertices;
    int needEdges;
    int foundVertices;
    int foundEdges;
    int baseComponents;

public:
    CutSelectRunner(const Graph* g);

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

    int criticalVertexCount() const;
    int criticalEdgeCount() const;
};
