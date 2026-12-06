#include "PathRunners.h"
#include "GraphAlgorithms.h"
#include "Validator.h"

static std::string distText(int d)
{
    if (d >= Graph::INF)
    {
        return "INF";
    }
    return std::to_string(d);
}

// ====================================================================== Dijkstra

DijkstraRunner::DijkstraRunner(const Graph* g, int sourceVertex)
    : AlgoRunner(g)
{
    source = sourceVertex;
    restart();
}

std::string DijkstraRunner::title() const
{
    return "Dijkstra's Shortest Path";
}

std::string DijkstraRunner::prompt() const
{
    if (!validInput)
    {
        return "Dijkstra cannot be used: the graph has a negative weight.";
    }
    if (done)
    {
        return "All reachable districts are settled.";
    }
    return "Click the unsettled vertex with the smallest tentative distance.";
}

void DijkstraRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    validInput = !graph->hasNegativeWeight();
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        dist[v] = Graph::INF;
        parents[v] = -1;
        settled[v] = false;
    }
    dist[source] = 0;
    vState[source] = VS_FRONTIER;
    note = "Start: distance of " + name(source) + " is 0, all others are INF.";
    if (!validInput)
    {
        done = true;
        note = "Rejected: Dijkstra needs non-negative weights.";
    }
}

int DijkstraRunner::smallestTentative() const
{
    int best = Graph::INF;
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (!settled[v] && dist[v] < best)
        {
            best = dist[v];
        }
    }
    return best;
}

int DijkstraRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX;
}

bool DijkstraRunner::isLegal(int kind, int id) const
{
    if (done || kind != MOVE_VERTEX)
    {
        return false;
    }
    if (id < 0 || id >= graph->vertexCount() || settled[id] || dist[id] >= Graph::INF)
    {
        return false;
    }
    return dist[id] == smallestTentative();
}

void DijkstraRunner::apply(int kind, int id)
{
    int u = id;
    settled[u] = true;
    vState[u] = VS_DONE;
    if (parents[u] >= 0)
    {
        eState[parents[u]] = VS_ACCEPT;
    }
    std::string changes;
    for (int i = 0; i < graph->adjCount(u); i++)
    {
        int e = graph->adjEdge(u, i);
        int w = graph->otherEnd(e, u);
        if (settled[w])
        {
            continue;
        }
        int candidate = dist[u] + graph->edgeWeight(e);
        if (candidate < dist[w])
        {
            if (parents[w] >= 0)
            {
                eState[parents[w]] = VS_NEUTRAL;
            }
            dist[w] = candidate;
            parents[w] = e;
            vState[w] = VS_FRONTIER;
            eState[e] = VS_FRONTIER;
            changes += " " + name(w) + "=" + std::to_string(candidate);
        }
    }
    note = "Settled " + name(u) + " (distance " + std::to_string(dist[u]) + ").";
    if (changes.size() > 0)
    {
        note += " Relaxed:" + changes + ".";
    }
    else
    {
        note += " No distance improved.";
    }
    if (smallestTentative() >= Graph::INF)
    {
        done = true;
        note += " Nothing left to settle: Dijkstra is complete.";
    }
}

void DijkstraRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    int best = smallestTentative();
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (!settled[v] && dist[v] == best)
        {
            kind = MOVE_VERTEX;
            id = v;
            return;
        }
    }
}

int DijkstraRunner::panelLines() const
{
    return graph->vertexCount() + 1;
}

std::string DijkstraRunner::panelLine(int i)  const
{
    if (i == 0)
    {
        return "Vertex   distance   status";
    }
    int v = i - 1;
    std::string status = "unsettled";
    if (settled[v])
    {
        status = "settled";
    }
    return name(v) + "   " + distText(dist[v]) + "   " + status;
}

std::string DijkstraRunner::vertexTag(int v) const
{
    return distText(dist[v]);
}

bool DijkstraRunner::verify(std::string& report) const
{
    if (!validInput)
    {
        report = "negative weights are not allowed for Dijkstra";
        return false;
    }
    return Validator::checkShortestPaths(*graph, source, dist, parents, report);
}

std::string DijkstraRunner::resultText() const
{
    std::string text = "Shortest distances from " + name(source) + ":";
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        text += " " + name(v) + "=" + distText(dist[v]);
    }
    return text;
}

int DijkstraRunner::distance(int v) const
{
    return dist[v];
}

int DijkstraRunner::parentEdgeOf(int v) const
{
    return parents[v];
}

bool DijkstraRunner::isSettled(int v) const
{
    return settled[v];
}

void DijkstraRunner::pathTo(int target, IntArray& vertices) const
{
    vertices.clear();
    if (dist[target] >= Graph::INF)
    {
        return;
    }
    IntArray reversed;
    int cur = target;
    int guard = 0;
    while (cur != source && guard <= graph->vertexCount())
    {
        reversed.add(cur);
        int e = parents[cur];
        if (e < 0)
        {
            return;
        }
        cur = graph->otherEnd(e, cur);
        guard++;
    }
    reversed.add(source);
    for (int i = reversed.size() - 1; i >= 0; i--)
    {
        vertices.add(reversed.get(i));
    }
}

// ====================================================================== Bellman-Ford

BellmanFordRunner::BellmanFordRunner(const Graph* g, int sourceVertex)
    : AlgoRunner(g)
{
    source = sourceVertex;
    restart();
}

std::string BellmanFordRunner::title() const
{
    return "Bellman-Ford";
}

std::string BellmanFordRunner::prompt() const
{
    if (done)
    {
        if (negativeCycle)
        {
            return "A negative cycle is reachable from the source.";
        }
        return "No negative cycle is reachable: distances are final.";
    }
    if (anyImprovingLeft())
    {
        return "Pass " + std::to_string(pass) + ": click an edge that improves a distance.";
    }
    return "Pass " + std::to_string(pass) + ": no edge improves any more. Press End pass.";
}

void BellmanFordRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    pass = 1;
    changedInPass = 0;
    negativeCycle = false;
    witnessEdge = -1;
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        dist[v] = Graph::INF;
        parents[v] = -1;
    }
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        processed[e] = false;
    }
    dist[source] = 0;
    vState[source] = VS_FRONTIER;
    note = "Start: distance of " + name(source) + " is 0. Weights stay as they are (negative is allowed).";
}

bool BellmanFordRunner::improves(int e, int& tail, int& head) const
{
    int a = graph->edgeFrom(e);
    int b = graph->edgeTo(e);
    int w = graph->edgeWeight(e);
    if (dist[a] < Graph::INF && dist[a] + w < dist[b])
    {
        tail = a;
        head = b;
        return true;
    }
    if (!graph->edgeDirected(e) && dist[b] < Graph::INF && dist[b] + w < dist[a])
    {
        tail = b;
        head = a;
        return true;
    }
    return false;
}

bool BellmanFordRunner::anyImprovingLeft() const
{
    int tail = 0;
    int head = 0;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (!processed[e] && improves(e, tail, head))
        {
            return true;
        }
    }
    return false;
}

int BellmanFordRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_EDGE | MASK_ANSWER;
}

bool BellmanFordRunner::isLegal(int kind, int id) const
{
    if (done)
    {
        return false;
    }
    if (kind == MOVE_EDGE)
    {
        int tail = 0;
        int head = 0;
        return id >= 0 && id < graph->edgeCount() && !processed[id] && improves(id, tail, head);
    }
    if (kind == MOVE_ANSWER)
    {
        return id == 1 && !anyImprovingLeft();
    }
    return false;
}

void BellmanFordRunner::apply(int kind, int id)
{
    if (kind == MOVE_EDGE)
    {
        int tail = 0;
        int head = 0;
        improves(id, tail, head);
        processed[id] = true;
        if (pass >= graph->vertexCount())
        {
            // still improving in pass V: a negative cycle is reachable
            negativeCycle = true;
            witnessEdge = id;
            eState[id] = VS_REJECT;
            done = true;
            note = "Pass " + std::to_string(pass) + " (the V-th pass): " + graph->edgeListLine(id)
                 + " still improves " + name(head) + ". A negative cycle is reachable!";
            return;
        }
        if (parents[head] >= 0 && eState[parents[head]] == VS_ACCEPT)
        {
            eState[parents[head]] = VS_NEUTRAL;
        }
        dist[head] = dist[tail] + graph->edgeWeight(id);
        parents[head] = id;
        eState[id] = VS_ACCEPT;
        vState[head] = VS_FRONTIER;
        changedInPass++;
        note = "Relaxed " + graph->edgeListLine(id) + ": distance of " + name(head)
             + " becomes " + std::to_string(dist[head]) + ".";
        return;
    }
    // End pass
    if (changedInPass == 0)
    {
        done = true;
        note = "Pass " + std::to_string(pass) + " changed nothing: distances are final, no negative cycle.";
        return;
    }
    note = "End of pass " + std::to_string(pass) + " (" + std::to_string(changedInPass) + " improvements).";
    pass++;
    changedInPass = 0;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        processed[e] = false;
    }
}

void BellmanFordRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    int tail = 0;
    int head = 0;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (!processed[e] && improves(e, tail, head))
        {
            kind = MOVE_EDGE;
            id = e;
            return;
        }
    }
    kind = MOVE_ANSWER;
    id = 1;
}

int BellmanFordRunner::panelLines() const
{
    return graph->vertexCount() + 2;
}

std::string BellmanFordRunner::panelLine(int i) const
{
    if (i == 0)
    {
        return "Pass " + std::to_string(pass) + " of " + std::to_string(graph->vertexCount())
             + "   improvements this pass: " + std::to_string(changedInPass);
    }
    if (i == 1)
    {
        return "Vertex   distance";
    }
    int v = i - 2;
    return name(v) + "   " + distText(dist[v]);
}

std::string BellmanFordRunner::vertexTag(int v) const
{
    return distText(dist[v]);
}

int BellmanFordRunner::answerCount() const
{
    return 1;
}

int BellmanFordRunner::answerValue(int i) const
{
    return 1;
}

std::string BellmanFordRunner::answerLabel(int i) const
{
    return "End pass";
}

bool BellmanFordRunner::verify(std::string& report) const
{
    return Validator::checkBellmanFord(*graph, source, dist, negativeCycle, report);
}

std::string BellmanFordRunner::resultText() const
{
    if (negativeCycle)
    {
        return "A negative cycle is reachable from " + name(source) + ": shortest paths do not exist.";
    }
    std::string text = "Shortest distances from " + name(source) + ":";
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        text += " " + name(v) + "=" + distText(dist[v]);
    }
    return text;
}

int BellmanFordRunner::distance(int v) const
{
    return dist[v];
}

int BellmanFordRunner::parentEdgeOf(int v) const
{
    return parents[v];
}

bool BellmanFordRunner::foundNegativeCycle() const
{
    return negativeCycle;
}

int BellmanFordRunner::currentPass() const
{
    return pass;
}

// ====================================================================== Route

RouteRunner::RouteRunner(const Graph* g, int startVertex, int targetVertex)
    : AlgoRunner(g)
{
    start = startVertex;
    target = targetVertex;
    restart();
}

std::string RouteRunner::title() const
{
    return "Escape Route";
}

std::string RouteRunner::prompt() const
{
    if (done)
    {
        return "You reached " + name(target) + ".";
    }
    return "Click a neighbouring district to travel there. Every street adds heat.";
}

void RouteRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    current = start;
    cost = 0;
    heatLast = 0;
    walked.clear();
    walked.add(start);
    vState[start] = VS_CURRENT;
    vState[target] = VS_FRONTIER;
    note = "You are at " + name(start) + ". Reach " + name(target) + ".";
    if (start == target)
    {
        done = true;
    }
}

int RouteRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX;
}

bool RouteRunner::isLegal(int kind, int id) const
{
    if (done || kind != MOVE_VERTEX)
    {
        return false;
    }
    if (id < 0 || id >= graph->vertexCount())
    {
        return false;
    }
    return graph->edgeBetween(current, id) >= 0;
}

void RouteRunner::apply(int kind, int id)
{
    // the cheapest of the parallel streets is used
    int best = -1;
    for (int i = 0; i < graph->adjCount(current); i++)
    {
        int e = graph->adjEdge(current, i);
        if (graph->otherEnd(e, current) == id)
        {
            if (best == -1 || graph->edgeWeight(e) < graph->edgeWeight(best))
            {
                best = e;
            }
        }
    }
    int w = graph->edgeWeight(best);
    heatLast = (w > 0) ? w : 0;
    cost += w;
    eState[best] = VS_ACCEPT;
    vState[current] = VS_DONE;
    current = id;
    vState[current] = VS_CURRENT;
    walked.add(id);
    note = "Travelled to " + name(id) + " (cost " + std::to_string(w) + "). Total cost " + std::to_string(cost) + ".";
    if (current == target)
    {
        done = true;
        note += " Escaped!";
    }
}

void RouteRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    // the first step of a cheapest route from where the player stands now
    int bestFirst = -1;
    int bestTotal = Graph::INF;
    for (int i = 0; i < graph->adjCount(current); i++)
    {
        int e = graph->adjEdge(current, i);
        int w = graph->otherEnd(e, current);
        int rest = bestCost(graph, w, target);
        if (rest >= Graph::INF)
        {
            continue;
        }
        int total = graph->edgeWeight(e) + rest;
        if (total < bestTotal)
        {
            bestTotal = total;
            bestFirst = w;
        }
    }
    if (bestFirst != -1)
    {
        kind = MOVE_VERTEX;
        id = bestFirst;
    }
}

int RouteRunner::panelLines() const
{
    return 3;
}

std::string RouteRunner::panelLine(int i) const
{
    if (i == 0)
    {
        std::string line = "Route: ";
        for (int k = 0; k < walked.size(); k++)
        {
            line += name(walked.get(k)) + " ";
        }
        return line;
    }
    if (i == 1)
    {
        return "Route cost so far: " + std::to_string(cost);
    }
    return "Best possible cost: " + std::to_string(bestCost(graph, start, target));
}

int RouteRunner::lastHeat() const
{
    return heatLast;
}

bool RouteRunner::verify(std::string& report) const
{
    if (current != target)
    {
        report = "the route does not end at the target";
        return false;
    }
    return Validator::checkPath(*graph, walked, cost, report);
}

std::string RouteRunner::resultText() const
{
    return "Best route cost from " + name(start) + " to " + name(target) + ": "
         + std::to_string(bestCost(graph, start, target));
}

int RouteRunner::routeCost() const
{
    return cost;
}

int RouteRunner::position() const
{
    return current;
}

const IntArray& RouteRunner::route() const
{
    return walked;
}

int RouteRunner::bestCost(const Graph* g, int from, int to)
{
    int dist[Graph::MAX_V];
    int parent[Graph::MAX_V];
    if (!GraphAlgorithms::dijkstra(*g, from, dist, parent))
    {
        return Graph::INF;
    }
    return dist[to];
}
