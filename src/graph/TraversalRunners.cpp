#include "TraversalRunners.h"
#include "Validator.h"

// ====================================================================== BFS

BfsRunner::BfsRunner(const Graph* g, int startVertex)
    : AlgoRunner(g)
{
    start = startVertex;
    restart();
}

std::string BfsRunner::title() const
{
    return "Breadth-First Search";
}

std::string BfsRunner::prompt() const
{
    if (done)
    {
        return "BFS is complete.";
    }
    return "Click the vertex at the FRONT of the queue.";
}

void BfsRunner::restart()
{
    clearStates();
    queueItems.clear();
    order.clear();
    head = 0;
    done = false;
    moveCount = 0;
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        discovered[v] = false;
        layers[v] = -1;
        parents[v] = -1;
    }
    discovered[start] = true;
    layers[start] = 0;
    queueItems.add(start);
    vState[start] = VS_FRONTIER;
    note = "Start: put " + name(start) + " in the queue.";
}

int BfsRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX;
}

bool BfsRunner::isLegal(int kind, int id) const
{
    if (done || kind != MOVE_VERTEX)
    {
        return false;
    }
    return head < queueItems.size() && queueItems.get(head) == id;
}

void BfsRunner::apply(int kind, int id)
{
    int u = id;
    head++;
    vState[u] = VS_CURRENT;
    std::string added;
    for (int i = 0; i < graph->adjCount(u); i++)
    {
        int e = graph->adjEdge(u, i);
        int w = graph->otherEnd(e, u);
        if (!discovered[w])
        {
            discovered[w] = true;
            layers[w] = layers[u] + 1;
            parents[w] = e;
            queueItems.add(w);
            vState[w] = VS_FRONTIER;
            eState[e] = VS_ACCEPT;
            if (added.size() > 0)
            {
                added += ", ";
            }
            added += name(w);
        }
    }
    order.add(u);
    vState[u] = VS_DONE;
    note = "Removed " + name(u) + " from the queue.";
    if (added.size() > 0)
    {
        note += " Added: " + added + ".";
    }
    else
    {
        note += " No new neighbours.";
    }
    if (head >= queueItems.size())
    {
        done = true;
        note += " The queue is empty: BFS is complete.";
    }
}

void BfsRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (!done && head < queueItems.size())
    {
        kind = MOVE_VERTEX;
        id = queueItems.get(head);
    }
}

int BfsRunner::panelLines() const
{
    return 3;
}

std::string BfsRunner::panelLine(int i) const
{
    if (i == 0)
    {
        std::string line = "Queue (front first): ";
        for (int k = head; k < queueItems.size(); k++)
        {
            line += name(queueItems.get(k)) + " ";
        }
        return line;
    }
    if (i == 1)
    {
        std::string line = "Visited order: ";
        for (int k = 0; k < order.size(); k++)
        {
            line += name(order.get(k)) + " ";
        }
        return line;
    }
    return "Layer = number of streets from " + name(start);
}

std::string BfsRunner::vertexTag(int v) const
{
    if (!discovered[v])
    {
        return "";
    }
    return "L" + std::to_string(layers[v]);
}

bool BfsRunner::verify(std::string& report) const
{
    if (!Validator::checkTraversal(*graph, start, order, parents, report))
    {
        return false;
    }
    return Validator::checkBfsLayers(*graph, start, order, layers, report);
}

std::string BfsRunner::resultText() const
{
    std::string text = "BFS order from " + name(start) + ": ";
    for (int k = 0; k < order.size(); k++)
    {
        text += name(order.get(k)) + " ";
    }
    return text;
}

const IntArray& BfsRunner::visitOrder() const
{
    return order;
}

int BfsRunner::layerOf(int v) const
{
    return layers[v];
}

int BfsRunner::parentEdgeOf(int v) const
{
    return parents[v];
}

bool BfsRunner::wasDiscovered(int v) const
{
    return discovered[v];
}

// ====================================================================== DFS

DfsRunner::DfsRunner(const Graph* g, int startVertex, bool visitEverything)
    : AlgoRunner(g)
{
    start = startVertex;
    coverAll = visitEverything;
    restart();
}

std::string DfsRunner::title() const
{
    return "Depth-First Search";
}

std::string DfsRunner::prompt() const
{
    if (done)
    {
        return "DFS is complete.";
    }
    return "Click an unvisited neighbour of the vertex on top of the stack.";
}

void DfsRunner::startTree(int v)
{
    disc[v] = timer;
    low[v] = timer;
    timer++;
    parents[v] = -1;
    isRoot[v] = true;
    stack.add(v);
    order.add(v);
    vState[v] = VS_CURRENT;
}

void DfsRunner::restart()
{
    clearStates();
    stack.clear();
    order.clear();
    timer = 0;
    done = false;
    moveCount = 0;
    cycleSeen = false;
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        disc[v] = -1;
        low[v] = -1;
        parents[v] = -1;
        isRoot[v] = false;
        rootChildren[v] = 0;
        articulation[v] = false;
    }
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        bridge[e] = false;
    }
    startTree(start);
    note = "Start: push " + name(start) + " on the stack.";
    settle();
}

// Backtracks until the vertex on top has an unvisited neighbour (or the search ends).
void DfsRunner::settle()
{
    while (true)
    {
        if (stack.size() == 0)
        {
            int next = -1;
            if (coverAll)
            {
                for (int v = 0; v < graph->vertexCount(); v++)
                {
                    if (disc[v] == -1)
                    {
                        next = v;
                        break;
                    }
                }
            }
            if (next == -1)
            {
                done = true;
                note += " The stack is empty: DFS is complete.";
                return;
            }
            startTree(next);
            note += " New search tree from " + name(next) + ".";
            continue;
        }
        int u = stack.get(stack.size() - 1);
        bool pending = false;
        for (int i = 0; i < graph->adjCount(u); i++)
        {
            int e = graph->adjEdge(u, i);
            int w = graph->otherEnd(e, u);
            if (disc[w] == -1)
            {
                pending = true;
            }
            else if (e != parents[u] && e != parents[w])
            {
                // a back edge: it can lower the low-link value and closes a cycle
                if (disc[w] < low[u])
                {
                    low[u] = disc[w];
                }
                cycleSeen = true;
            }
        }
        if (pending)
        {
            vState[u] = VS_CURRENT;
            return;
        }
        // u is finished: backtrack
        stack.removeLast();
        vState[u] = VS_DONE;
        note += " Backtrack from " + name(u) + ".";
        if (stack.size() > 0)
        {
            int p = stack.get(stack.size() - 1);
            if (low[u] < low[p])
            {
                low[p] = low[u];
            }
            if (low[u] > disc[p])
            {
                bridge[parents[u]] = true;
            }
            if (isRoot[p])
            {
                rootChildren[p]++;
            }
            else if (low[u] >= disc[p])
            {
                articulation[p] = true;
            }
            vState[p] = VS_CURRENT;
        }
        else if (isRoot[u] && rootChildren[u] >= 2)
        {
            articulation[u] = true;
        }
    }
}

int DfsRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX;
}

bool DfsRunner::isLegal(int kind, int id) const
{
    if (done || kind != MOVE_VERTEX || stack.size() == 0)
    {
        return false;
    }
    if (id < 0 || id >= graph->vertexCount() || disc[id] != -1)
    {
        return false;
    }
    int u = stack.get(stack.size() - 1);
    return graph->edgeBetween(u, id) >= 0;
}

void DfsRunner::apply(int kind, int id)
{
    int u = stack.get(stack.size() - 1);
    int e = graph->edgeBetween(u, id);
    parents[id] = e;
    disc[id] = timer;
    low[id] = timer;
    timer++;
    stack.add(id);
    order.add(id);
    eState[e] = VS_ACCEPT;
    vState[u] = VS_FRONTIER;
    vState[id] = VS_CURRENT;
    note = "Go from " + name(u) + " to " + name(id) + ".";
    settle();
}

void DfsRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done || stack.size() == 0)
    {
        return;
    }
    int u = stack.get(stack.size() - 1);
    int best = -1;
    for (int i = 0; i < graph->adjCount(u); i++)
    {
        int w = graph->otherEnd(graph->adjEdge(u, i), u);
        if (disc[w] == -1 && (best == -1 || w < best))
        {
            best = w;
        }
    }
    if (best != -1)
    {
        kind = MOVE_VERTEX;
        id = best;
    }
}

int DfsRunner::panelLines() const
{
    return 3;
}

std::string DfsRunner::panelLine(int i) const
{
    if (i == 0)
    {
        std::string line = "Stack (top on the right): ";
        for (int k = 0; k < stack.size(); k++)
        {
            line += name(stack.get(k)) + " ";
        }
        return line;
    }
    if (i == 1)
    {
        std::string line = "Visit order: ";
        for (int k = 0; k < order.size(); k++)
        {
            line += name(order.get(k)) + " ";
        }
        return line;
    }
    if (cycleSeen)
    {
        return "A back edge was seen: the graph has a cycle.";
    }
    return "Tags show discovery time / low-link value.";
}

std::string DfsRunner::vertexTag(int v) const
{
    if (disc[v] == -1)
    {
        return "";
    }
    return std::to_string(disc[v]) + "/" + std::to_string(low[v]);
}

bool DfsRunner::verify(std::string& report) const
{
    if (coverAll)
    {
        return true;
    }
    return Validator::checkDfsTree(*graph, start, order, parents, report);
}

std::string DfsRunner::resultText() const
{
    std::string text = "DFS order from " + name(start) + ": ";
    for (int k = 0; k < order.size(); k++)
    {
        text += name(order.get(k)) + " ";
    }
    return text;
}

const IntArray& DfsRunner::visitOrder() const
{
    return order;
}

int DfsRunner::discovery(int v) const
{
    return disc[v];
}

int DfsRunner::lowLink(int v) const
{
    return low[v];
}

int DfsRunner::parentEdgeOf(int v) const
{
    return parents[v];
}

bool DfsRunner::isArticulation(int v) const
{
    return articulation[v];
}

bool DfsRunner::isBridge(int e) const
{
    return bridge[e];
}

bool DfsRunner::foundCycle() const
{
    return cycleSeen;
}
