#include "FlowRunners.h"
#include "Validator.h"

// ====================================================================== Edmonds-Karp

FlowRunner::FlowRunner(const Graph* g, int sourceVertex, int sinkVertex)
    : AlgoRunner(g)
{
    source = sourceVertex;
    sink = sinkVertex;
    restart();
}

std::string FlowRunner::title() const
{
    return "Maximum flow (Edmonds-Karp)";
}

std::string FlowRunner::prompt() const
{
    if (done)
    {
        return "Maximum flow found. The gold streets form the minimum cut.";
    }
    if (path.size() == 1 && distToSink[source] >= Graph::INF)
    {
        return "No augmenting path is left. Press 'No path left'.";
    }
    return "Build a shortest augmenting path: click the next vertex (residual room needed, d must drop by 1).";
}

void FlowRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        flow[e] = 0;
    }
    for (int v = 0; v < Graph::MAX_V; v++)
    {
        sourceSide[v] = false;
    }
    totalFlow = 0;
    augmentations = 0;
    lastBottleneck = 0;
    cutKnown = false;
    path.clear();
    path.add(source);
    computeDistances();
    showPath();
    note = "Flow starts at 0. Residual room = capacity - flow, plus flow that can be cancelled backwards.";
}

int FlowRunner::residual(int u, int v) const
{
    int total = 0;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (graph->edgeFrom(e) == u && graph->edgeTo(e) == v)
        {
            total += graph->edgeCapacity(e) - flow[e];
        }
        if (graph->edgeFrom(e) == v && graph->edgeTo(e) == u)
        {
            total += flow[e];
        }
    }
    return total;
}

void FlowRunner::computeDistances()
{
    int n = graph->vertexCount();
    for (int v = 0; v < n; v++)
    {
        distToSink[v] = Graph::INF;
    }
    IntArray queueItems;
    distToSink[sink] = 0;
    queueItems.add(sink);
    int head = 0;
    while (head < queueItems.size())
    {
        int x = queueItems.get(head);
        head++;
        for (int v = 0; v < n; v++)
        {
            if (distToSink[v] >= Graph::INF && residual(v, x) > 0)
            {
                distToSink[v] = distToSink[x] + 1;
                queueItems.add(v);
            }
        }
    }
}

void FlowRunner::pushAlong(int u, int v, int amount)
{
    int left = amount;
    for (int e = 0; e < graph->edgeCount() && left > 0; e++)
    {
        if (graph->edgeFrom(e) == u && graph->edgeTo(e) == v)
        {
            int room = graph->edgeCapacity(e) - flow[e];
            int use = room < left ? room : left;
            flow[e] += use;
            left -= use;
        }
    }
    for (int e = 0; e < graph->edgeCount() && left > 0; e++)
    {
        if (graph->edgeFrom(e) == v && graph->edgeTo(e) == u)
        {
            int use = flow[e] < left ? flow[e] : left;
            flow[e] -= use;
            left -= use;
        }
    }
}

void FlowRunner::augment()
{
    int bottleneck = Graph::INF;
    for (int i = 0; i + 1 < path.size(); i++)
    {
        int r = residual(path.get(i), path.get(i + 1));
        if (r < bottleneck)
        {
            bottleneck = r;
        }
    }
    std::string text = "Path";
    for (int i = 0; i < path.size(); i++)
    {
        text += " " + name(path.get(i));
    }
    for (int i = 0; i + 1 < path.size(); i++)
    {
        pushAlong(path.get(i), path.get(i + 1), bottleneck);
    }
    totalFlow += bottleneck;
    augmentations++;
    lastBottleneck = bottleneck;
    note = text + ": bottleneck " + std::to_string(bottleneck) + " pushed. Total flow = " + std::to_string(totalFlow) + ".";
    path.clear();
    path.add(source);
    computeDistances();
}

void FlowRunner::showPath()
{
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        vState[v] = VS_NEUTRAL;
    }
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (flow[e] >= graph->edgeCapacity(e) && flow[e] > 0)
        {
            eState[e] = VS_DONE;
        }
        else if (flow[e] > 0)
        {
            eState[e] = VS_ACCEPT;
        }
        else
        {
            eState[e] = VS_NEUTRAL;
        }
    }
    for (int i = 0; i < path.size(); i++)
    {
        vState[path.get(i)] = VS_CURRENT;
        if (i + 1 < path.size())
        {
            int a = path.get(i);
            int b = path.get(i + 1);
            for (int e = 0; e < graph->edgeCount(); e++)
            {
                bool match = (graph->edgeFrom(e) == a && graph->edgeTo(e) == b) ||
                             (graph->edgeFrom(e) == b && graph->edgeTo(e) == a);
                if (match)
                {
                    eState[e] = VS_CURRENT;
                }
            }
        }
    }
    if (path.size() == 1)
    {
        vState[sink] = VS_FRONTIER;
    }
}

void FlowRunner::finish()
{
    int n = graph->vertexCount();
    for (int v = 0; v < n; v++)
    {
        sourceSide[v] = false;
    }
    IntArray queueItems;
    sourceSide[source] = true;
    queueItems.add(source);
    int head = 0;
    while (head < queueItems.size())
    {
        int x = queueItems.get(head);
        head++;
        for (int v = 0; v < n; v++)
        {
            if (!sourceSide[v] && residual(x, v) > 0)
            {
                sourceSide[v] = true;
                queueItems.add(v);
            }
        }
    }
    cutKnown = true;
    done = true;
    for (int v = 0; v < n; v++)
    {
        vState[v] = sourceSide[v] ? VS_ACCEPT : VS_NEUTRAL;
    }
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        bool crossing = sourceSide[graph->edgeFrom(e)] && !sourceSide[graph->edgeTo(e)];
        if (crossing)
        {
            eState[e] = VS_CURRENT;
        }
        else if (flow[e] > 0)
        {
            eState[e] = VS_ACCEPT;
        }
        else
        {
            eState[e] = VS_NEUTRAL;
        }
    }
    note = "No augmenting path exists. Max flow = " + std::to_string(totalFlow)
         + " = capacity of the cut between the green side and the rest.";
}

int FlowRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX | MASK_ANSWER;
}

bool FlowRunner::isLegal(int kind, int id) const
{
    if (done)
    {
        return false;
    }
    int cur = path.get(path.size() - 1);
    if (kind == MOVE_VERTEX)
    {
        if (id < 0 || id >= graph->vertexCount() || distToSink[cur] >= Graph::INF)
        {
            return false;
        }
        return residual(cur, id) > 0 && distToSink[id] == distToSink[cur] - 1;
    }
    if (kind == MOVE_ANSWER)
    {
        return id == 1 && path.size() == 1 && distToSink[source] >= Graph::INF;
    }
    return false;
}

void FlowRunner::apply(int kind, int id)
{
    if (kind == MOVE_ANSWER)
    {
        finish();
        return;
    }
    int cur = path.get(path.size() - 1);
    path.add(id);
    if (id == sink)
    {
        augment();
        showPath();
        return;
    }
    note = "Moved " + name(cur) + " -> " + name(id) + " (residual room " + std::to_string(residual(cur, id)) + ").";
    showPath();
}

void FlowRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    if (path.size() == 1 && distToSink[source] >= Graph::INF)
    {
        kind = MOVE_ANSWER;
        id = 1;
        return;
    }
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (isLegal(MOVE_VERTEX, v))
        {
            kind = MOVE_VERTEX;
            id = v;
            return;
        }
    }
}

int FlowRunner::panelLines() const
{
    return graph->edgeCount() + 2;
}

std::string FlowRunner::panelLine(int i) const
{
    if (i == 0)
    {
        return "Flow value " + std::to_string(totalFlow) + "   augmenting paths " + std::to_string(augmentations);
    }
    if (i == 1)
    {
        return "Street   flow/capacity   last bottleneck " + std::to_string(lastBottleneck);
    }
    int e = i - 2;
    std::string text = name(graph->edgeFrom(e)) + " -> " + name(graph->edgeTo(e)) + "   "
                     + std::to_string(flow[e]) + "/" + std::to_string(graph->edgeCapacity(e));
    if (flow[e] >= graph->edgeCapacity(e))
    {
        text += "  full";
    }
    return text;
}

std::string FlowRunner::vertexTag(int v) const
{
    if (done)
    {
        return sourceSide[v] ? "S" : "T";
    }
    if (distToSink[v] >= Graph::INF)
    {
        return "d=-";
    }
    return "d=" + std::to_string(distToSink[v]);
}

std::string FlowRunner::edgeTag(int e) const
{
    return std::to_string(flow[e]) + "/" + std::to_string(graph->edgeCapacity(e));
}

int FlowRunner::answerCount() const
{
    return 1;
}

int FlowRunner::answerValue(int i) const
{
    return 1;
}

std::string FlowRunner::answerLabel(int i) const
{
    return "No path left";
}

bool FlowRunner::verify(std::string& report) const
{
    if (!done)
    {
        report = "The flow is not finished.";
        return false;
    }
    return Validator::checkFlow(*graph, source, sink, flow, totalFlow, sourceSide, report);
}

std::string FlowRunner::resultText() const
{
    std::string text = "Maximum flow = " + std::to_string(totalFlow);
    if (cutKnown)
    {
        text += ". Minimum cut capacity = " + std::to_string(cutCapacity()) + " (source side:";
        for (int v = 0; v < graph->vertexCount(); v++)
        {
            if (sourceSide[v])
            {
                text += " " + name(v);
            }
        }
        text += ").";
    }
    return text;
}

int FlowRunner::flowValue() const
{
    return totalFlow;
}

int FlowRunner::flowOn(int e) const
{
    return flow[e];
}

int FlowRunner::cutCapacity() const
{
    int total = 0;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (sourceSide[graph->edgeFrom(e)] && !sourceSide[graph->edgeTo(e)])
        {
            total += graph->edgeCapacity(e);
        }
    }
    return total;
}

bool FlowRunner::inSourceSide(int v) const
{
    return sourceSide[v];
}

int FlowRunner::pathsUsed() const
{
    return augmentations;
}

// ====================================================================== Weak points

CutSelectRunner::CutSelectRunner(const Graph* g)
    : AlgoRunner(g)
{
    restart();
}

std::string CutSelectRunner::title() const
{
    return "Articulation points and bridges";
}

std::string CutSelectRunner::prompt() const
{
    if (done)
    {
        return "Every weak point is marked.";
    }
    return "Click each district or street whose removal splits the map into more pieces.";
}

void CutSelectRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    needVertices = 0;
    needEdges = 0;
    foundVertices = 0;
    foundEdges = 0;
    baseComponents = Validator::componentCount(*graph, -1, -1);
    for (int v = 0; v < Graph::MAX_V; v++)
    {
        isCritVertex[v] = false;
        marked[v] = false;
    }
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        isCritEdge[e] = false;
        markedEdge[e] = false;
    }
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (Validator::isCutVertex(*graph, v))
        {
            isCritVertex[v] = true;
            needVertices++;
        }
    }
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (Validator::isBridgeEdge(*graph, e))
        {
            isCritEdge[e] = true;
            needEdges++;
        }
    }
    note = "A weak point is a district (articulation point) or street (bridge) that holds the map together.";
    if (needVertices + needEdges == 0)
    {
        done = true;
    }
}

int CutSelectRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX | MASK_EDGE;
}

bool CutSelectRunner::isLegal(int kind, int id) const
{
    if (done)
    {
        return false;
    }
    if (kind == MOVE_VERTEX)
    {
        return id >= 0 && id < graph->vertexCount() && isCritVertex[id] && !marked[id];
    }
    if (kind == MOVE_EDGE)
    {
        return id >= 0 && id < graph->edgeCount() && isCritEdge[id] && !markedEdge[id];
    }
    return false;
}

void CutSelectRunner::apply(int kind, int id)
{
    if (kind == MOVE_VERTEX)
    {
        marked[id] = true;
        foundVertices++;
        vState[id] = VS_ACCEPT;
        int pieces = Validator::componentCount(*graph, id, -1);
        note = "Removing " + name(id) + " leaves " + std::to_string(pieces) + " pieces (the map had "
             + std::to_string(baseComponents) + "): an articulation point.";
    }
    else
    {
        markedEdge[id] = true;
        foundEdges++;
        eState[id] = VS_ACCEPT;
        int pieces = Validator::componentCount(*graph, -1, id);
        note = "Removing " + graph->edgeListLine(id) + " leaves " + std::to_string(pieces) + " pieces (the map had "
             + std::to_string(baseComponents) + "): a bridge.";
    }
    if (foundVertices == needVertices && foundEdges == needEdges)
    {
        done = true;
        note += " All weak points found.";
    }
}

void CutSelectRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (isCritVertex[v] && !marked[v])
        {
            kind = MOVE_VERTEX;
            id = v;
            return;
        }
    }
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (isCritEdge[e] && !markedEdge[e])
        {
            kind = MOVE_EDGE;
            id = e;
            return;
        }
    }
}

int CutSelectRunner::panelLines() const
{
    return 4;
}

std::string CutSelectRunner::panelLine(int i) const
{
    if (i == 0)
    {
        return "Articulation points found: " + std::to_string(foundVertices) + " of " + std::to_string(needVertices);
    }
    if (i == 1)
    {
        return "Bridges found: " + std::to_string(foundEdges) + " of " + std::to_string(needEdges);
    }
    if (i == 2)
    {
        return "Map pieces now: " + std::to_string(baseComponents);
    }
    return "Test: remove it and count the pieces again.";
}

std::string CutSelectRunner::vertexTag(int v) const
{
    if (marked[v])
    {
        return "cut";
    }
    return "";
}

bool CutSelectRunner::verify(std::string& report) const
{
    if (!done)
    {
        report = "Not every weak point is marked yet.";
        return false;
    }
    return Validator::checkCuts(*graph, marked, markedEdge, report);
}

std::string CutSelectRunner::resultText() const
{
    std::string text = "Articulation points:";
    int count = 0;
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (isCritVertex[v])
        {
            text += " " + name(v);
            count++;
        }
    }
    if (count == 0)
    {
        text += " none";
    }
    text += ".   Bridges:";
    count = 0;
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (isCritEdge[e])
        {
            text += " " + name(graph->edgeFrom(e)) + "-" + name(graph->edgeTo(e));
            count++;
        }
    }
    if (count == 0)
    {
        text += " none";
    }
    return text + ".";
}

int CutSelectRunner::criticalVertexCount() const
{
    return needVertices;
}

int CutSelectRunner::criticalEdgeCount() const
{
    return needEdges;
}
