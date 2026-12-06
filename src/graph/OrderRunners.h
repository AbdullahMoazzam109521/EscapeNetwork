#pragma once
#include "AlgoRunner.h"
#include "../common/IntArray.h"

// Kahn's topological sort. The panel shows the remaining in-degree of every vertex.
// The player clicks a vertex whose remaining in-degree is 0. When no such vertex is left
// but some vertices are not placed yet, a directed cycle exists: press "No valid order".
class TopoRunner : public AlgoRunner
{
private:
    int remaining[Graph::MAX_V];
    bool placed[Graph::MAX_V];
    IntArray order;
    bool cycleDeclared;

    bool anyAvailable() const;
    int firstAvailable() const;
    void markAvailable();

public:
    TopoRunner(const Graph* g);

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

    const IntArray& placedOrder() const;
    bool declaredCycle() const;
};

// Two-colouring with BFS. The player clicks the vertex at the front of the queue; its
// neighbours get the opposite group. If a neighbour already has the SAME group, the street
// between them proves the graph is not bipartite: the player clicks that street, then
// answers "Bipartite" or "Not bipartite".
class BipartiteRunner : public AlgoRunner
{
private:
    static const int PHASE_BFS = 0;
    static const int PHASE_EDGE = 1;
    static const int PHASE_ANSWER = 2;

    int color[Graph::MAX_V];
    IntArray queueItems;
    int head;
    int phase;
    int conflictEdge;
    bool conflictFound;

    void refill();

public:
    BipartiteRunner(const Graph* g);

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
    int vertexGroup(int v) const;
    int answerCount() const;
    int answerValue(int i) const;
    std::string answerLabel(int i) const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    bool foundConflict() const;
    int conflict() const;
    int groupOf(int v) const;
};
