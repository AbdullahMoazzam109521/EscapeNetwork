#pragma once
#include "AlgoRunner.h"
#include "UnionFind.h"
#include "../common/IntArray.h"

// Kruskal with Union-Find. The edges are shown in nondecreasing weight order. For the
// current edge the player decides: Accept (it joins two different components) or
// Reject (it would close a cycle).
class KruskalRunner : public AlgoRunner
{
private:
    int sorted[Graph::MAX_E];
    int cursor;
    UnionFind sets;
    IntArray accepted;
    int total;
    bool spanning;

    void finishIfComplete();

public:
    KruskalRunner(const Graph* g);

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
    int currentEdge() const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    const IntArray& chosenEdges() const;
    int totalWeight() const;
    bool isSpanning() const;
};

// Prim. The tree grows from a start vertex. The player clicks the cheapest edge that
// crosses from the tree to the outside (candidates are highlighted in blue).
class PrimRunner : public AlgoRunner
{
private:
    int start;
    bool inTree[Graph::MAX_V];
    IntArray chosen;
    int total;

    bool crosses(int e) const;
    int cheapestCrossing() const;      // smallest weight among crossing edges, INF if none
    void markCandidates();

public:
    PrimRunner(const Graph* g, int startVertex);

    std::string title() const;
    std::string prompt() const;
    void restart();
    int inputMask() const;
    bool isLegal(int kind, int id) const;
    void apply(int kind, int id);
    void canonical(int& kind, int& id) const;
    int panelLines() const;
    std::string panelLine(int i) const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    const IntArray& chosenEdges() const;
    int totalWeight() const;
};
