#pragma once
#include "AlgoRunner.h"
#include "../common/IntArray.h"

// Breadth-first search. The queue is shown on the panel. The player chooses which
// vertex leaves the queue next (it must be the front of the queue).
class BfsRunner : public AlgoRunner
{
private:
    int start;
    IntArray queueItems;
    int head;
    bool discovered[Graph::MAX_V];
    int layers[Graph::MAX_V];
    int parents[Graph::MAX_V];
    IntArray order;

public:
    BfsRunner(const Graph* g, int startVertex);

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

    const IntArray& visitOrder() const;
    int layerOf(int v) const;
    int parentEdgeOf(int v) const;
    bool wasDiscovered(int v) const;
};

// Depth-first search with an explicit stack. The player chooses the next unvisited
// neighbour of the vertex on top of the stack; backtracking happens by itself.
// Discovery times and low-link values are tracked, so the same runner finds
// bridges and articulation points when coverAll is true.
class DfsRunner : public AlgoRunner
{
private:
    int start;
    bool coverAll;
    IntArray stack;
    IntArray order;
    int timer;
    int disc[Graph::MAX_V];
    int low[Graph::MAX_V];
    int parents[Graph::MAX_V];
    bool isRoot[Graph::MAX_V];
    int rootChildren[Graph::MAX_V];
    bool articulation[Graph::MAX_V];
    bool bridge[Graph::MAX_E];
    bool cycleSeen;

    void startTree(int v);
    void settle();

public:
    DfsRunner(const Graph* g, int startVertex, bool visitEverything);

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

    const IntArray& visitOrder() const;
    int discovery(int v) const;
    int lowLink(int v) const;
    int parentEdgeOf(int v) const;
    bool isArticulation(int v) const;
    bool isBridge(int e) const;
    bool foundCycle() const;
};
