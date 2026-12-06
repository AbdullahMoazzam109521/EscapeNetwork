#include "TreeRunners.h"
#include "Validator.h"

// ====================================================================== Kruskal

KruskalRunner::KruskalRunner(const Graph* g)
    : AlgoRunner(g), sets(g->vertexCount())
{
    restart();
}

std::string KruskalRunner::title() const
{
    return "Kruskal + Union-Find";
}

std::string KruskalRunner::prompt() const
{
    if (done)
    {
        return "The tunnel network is complete.";
    }
    return "Accept the highlighted edge if it joins two different groups, otherwise Reject it.";
}

void KruskalRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    total = 0;
    accepted.clear();
    sets.reset(graph->vertexCount());
    int m = graph->edgeCount();
    for (int i = 0; i < m; i++)
    {
        sorted[i] = i;
    }
    // nondecreasing weight order, ties by edge id
    for (int i = 1; i < m; i++)
    {
        int e = sorted[i];
        int j = i - 1;
        while (j >= 0)
        {
            int f = sorted[j];
            bool bigger = (graph->edgeWeight(f) > graph->edgeWeight(e)) ||
                          (graph->edgeWeight(f) == graph->edgeWeight(e) && f > e);
            if (!bigger)
            {
                break;
            }
            sorted[j + 1] = f;
            j--;
        }
        sorted[j + 1] = e;
    }
    cursor = 0;
    spanning = false;
    note = "Edges are sorted by weight. Each vertex starts in its own group.";
    if (m == 0)
    {
        done = true;
    }
    else
    {
        eState[sorted[0]] = VS_CURRENT;
    }
}

int KruskalRunner::currentEdge() const
{
    if (done || cursor >= graph->edgeCount())
    {
        return -1;
    }
    return sorted[cursor];
}

int KruskalRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_ACCEPT;
}

bool KruskalRunner::isLegal(int kind, int id) const
{
    if (done || cursor >= graph->edgeCount())
    {
        return false;
    }
    if (kind != MOVE_ACCEPT && kind != MOVE_REJECT)
    {
        return false;
    }
    int e = sorted[cursor];
    if (id != e)
    {
        return false;
    }
    UnionFind copy = sets;
    bool different = !copy.sameSet(graph->edgeFrom(e), graph->edgeTo(e));
    if (kind == MOVE_ACCEPT)
    {
        return different;
    }
    return !different;
}

void KruskalRunner::finishIfComplete()
{
    int n = graph->vertexCount();
    if (accepted.size() == n - 1)
    {
        done = true;
        spanning = true;
        note += " All vertices are connected: the tunnel network is complete.";
        return;
    }
    if (cursor >= graph->edgeCount())
    {
        done = true;
        spanning = false;
        note += " No edges left: the graph is not connected (minimum spanning forest).";
    }
}

void KruskalRunner::apply(int kind, int id)
{
    int e = sorted[cursor];
    int a = graph->edgeFrom(e);
    int b = graph->edgeTo(e);
    if (kind == MOVE_ACCEPT)
    {
        sets.unite(a, b);
        accepted.add(e);
        total += graph->edgeWeight(e);
        eState[e] = VS_ACCEPT;
        vState[a] = VS_DONE;
        vState[b] = VS_DONE;
        note = "Accepted " + graph->edgeListLine(e) + ": it joined two groups.";
    }
    else
    {
        eState[e] = VS_REJECT;
        note = "Rejected " + graph->edgeListLine(e) + ": both ends are already in the same group (a cycle).";
    }
    cursor++;
    if (cursor < graph->edgeCount())
    {
        eState[sorted[cursor]] = VS_CURRENT;
    }
    finishIfComplete();
    if (done && cursor < graph->edgeCount())
    {
        eState[sorted[cursor]] = VS_NEUTRAL;
    }
}

void KruskalRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done || cursor >= graph->edgeCount())
    {
        return;
    }
    int e = sorted[cursor];
    UnionFind copy = sets;
    id = e;
    if (copy.sameSet(graph->edgeFrom(e), graph->edgeTo(e)))
    {
        kind = MOVE_REJECT;
    }
    else
    {
        kind = MOVE_ACCEPT;
    }
}

int KruskalRunner::panelLines() const
{
    return graph->edgeCount() + 2;
}

std::string KruskalRunner::panelLine(int i) const
{
    if (i == 0)
    {
        return "Sorted edges (accepted total = " + std::to_string(total) + ")";
    }
    if (i == 1)
    {
        return "groups: " + std::to_string(sets.setCount()) + "   accepted edges: " + std::to_string(accepted.size());
    }
    int k = i - 2;
    int e = sorted[k];
    std::string mark = "  ";
    if (eState[e] == VS_ACCEPT)
    {
        mark = "+ ";
    }
    else if (eState[e] == VS_REJECT)
    {
        mark = "x ";
    }
    else if (k == cursor && !done)
    {
        mark = "> ";
    }
    return mark + graph->edgeListLine(e);
}

std::string KruskalRunner::vertexTag(int v) const
{
    UnionFind copy = sets;
    return "g" + std::to_string(copy.find(v));
}

bool KruskalRunner::verify(std::string& report) const
{
    return Validator::checkSpanningTree(*graph, accepted, report);
}

std::string KruskalRunner::resultText() const
{
    std::string text = "Minimum spanning tree, total weight " + std::to_string(total) + ": ";
    for (int i = 0; i < accepted.size(); i++)
    {
        text += graph->edgeListLine(accepted.get(i)) + "; ";
    }
    return text;
}

const IntArray& KruskalRunner::chosenEdges() const
{
    return accepted;
}

int KruskalRunner::totalWeight() const
{
    return total;
}

bool KruskalRunner::isSpanning() const
{
    return spanning;
}

// ====================================================================== Prim

PrimRunner::PrimRunner(const Graph* g, int startVertex)
    : AlgoRunner(g)
{
    start = startVertex;
    restart();
}

std::string PrimRunner::title() const
{
    return "Prim's Algorithm";
}

std::string PrimRunner::prompt() const
{
    if (done)
    {
        return "Every district is powered.";
    }
    return "Click the cheapest edge that connects the tree to a new district.";
}

bool PrimRunner::crosses(int e) const
{
    return inTree[graph->edgeFrom(e)] != inTree[graph->edgeTo(e)];
}

int PrimRunner::cheapestCrossing() const
{
    int best = Graph::INF;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (crosses(e) && graph->edgeWeight(e) < best)
        {
            best = graph->edgeWeight(e);
        }
    }
    return best;
}

void PrimRunner::markCandidates()
{
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (eState[e] == VS_ACCEPT)
        {
            continue;
        }
        if (crosses(e))
        {
            eState[e] = VS_FRONTIER;
        }
        else
        {
            eState[e] = VS_NEUTRAL;
        }
    }
}

void PrimRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    total = 0;
    chosen.clear();
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        inTree[v] = false;
    }
    inTree[start] = true;
    vState[start] = VS_DONE;
    markCandidates();
    note = "Start the tree at " + name(start) + ". Blue edges are the candidates.";
    if (cheapestCrossing() >= Graph::INF)
    {
        done = true;
    }
}

int PrimRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_EDGE;
}

bool PrimRunner::isLegal(int kind, int id) const
{
    if (done || kind != MOVE_EDGE)
    {
        return false;
    }
    if (id < 0 || id >= graph->edgeCount() || !crosses(id))
    {
        return false;
    }
    return graph->edgeWeight(id) == cheapestCrossing();
}

void PrimRunner::apply(int kind, int id)
{
    int a = graph->edgeFrom(id);
    int b = graph->edgeTo(id);
    int added = inTree[a] ? b : a;
    inTree[added] = true;
    vState[added] = VS_DONE;
    eState[id] = VS_ACCEPT;
    chosen.add(id);
    total += graph->edgeWeight(id);
    markCandidates();
    note = "Added " + graph->edgeListLine(id) + ": " + name(added) + " joins the tree. Total " + std::to_string(total) + ".";
    if (cheapestCrossing() >= Graph::INF)
    {
        done = true;
        note += " No crossing edge is left: the tree is complete.";
    }
}

void PrimRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    int best = cheapestCrossing();
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (crosses(e) && graph->edgeWeight(e) == best)
        {
            kind = MOVE_EDGE;
            id = e;
            return;
        }
    }
}

int PrimRunner::panelLines() const
{
    return 3;
}

std::string PrimRunner::panelLine(int i) const
{
    if (i == 0)
    {
        std::string line = "Tree vertices: ";
        for (int v = 0; v < graph->vertexCount(); v++)
        {
            if (inTree[v])
            {
                line += name(v) + " ";
            }
        }
        return line;
    }
    if (i == 1)
    {
        std::string line = "Candidates: ";
        for (int e = 0; e < graph->edgeCount(); e++)
        {
            if (crosses(e))
            {
                line += name(graph->edgeFrom(e)) + "-" + name(graph->edgeTo(e)) + "(" + std::to_string(graph->edgeWeight(e)) + ") ";
            }
        }
        return line;
    }
    return "Total weight so far: " + std::to_string(total);
}

bool PrimRunner::verify(std::string& report) const
{
    return Validator::checkSpanningTree(*graph, chosen, report);
}

std::string PrimRunner::resultText() const
{
    return "Minimum spanning tree from " + name(start) + ", total weight " + std::to_string(total) + ".";
}

const IntArray& PrimRunner::chosenEdges() const
{
    return chosen;
}

int PrimRunner::totalWeight() const
{
    return total;
}
