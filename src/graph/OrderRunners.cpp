#include "OrderRunners.h"
#include "Validator.h"

// ====================================================================== Kahn

TopoRunner::TopoRunner(const Graph* g)
    : AlgoRunner(g)
{
    restart();
}

std::string TopoRunner::title() const
{
    return "Topological sort (Kahn)";
}

std::string TopoRunner::prompt() const
{
    if (done)
    {
        if (cycleDeclared)
        {
            return "A directed cycle blocks the schedule.";
        }
        return "The heist schedule is complete.";
    }
    if (anyAvailable())
    {
        return "Click a task whose remaining in-degree is 0 (blue) to schedule it next.";
    }
    return "No task is free any more. Press 'No valid order'.";
}

void TopoRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    order.clear();
    cycleDeclared = false;
    int n = graph->vertexCount();
    for (int v = 0; v < Graph::MAX_V; v++)
    {
        remaining[v] = 0;
        placed[v] = false;
    }
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        remaining[graph->edgeTo(e)]++;
    }
    markAvailable();
    note = "In-degree = number of tasks that must come first. Tasks with in-degree 0 are free.";
    if (n == 0)
    {
        done = true;
    }
}

void TopoRunner::markAvailable()
{
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (placed[v])
        {
            vState[v] = VS_DONE;
        }
        else if (remaining[v] == 0)
        {
            vState[v] = VS_FRONTIER;
        }
        else
        {
            vState[v] = VS_NEUTRAL;
        }
    }
}

bool TopoRunner::anyAvailable() const
{
    return firstAvailable() >= 0;
}

int TopoRunner::firstAvailable() const
{
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (!placed[v] && remaining[v] == 0)
        {
            return v;
        }
    }
    return -1;
}

int TopoRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_VERTEX | MASK_ANSWER;
}

bool TopoRunner::isLegal(int kind, int id) const
{
    if (done)
    {
        return false;
    }
    if (kind == MOVE_VERTEX)
    {
        return id >= 0 && id < graph->vertexCount() && !placed[id] && remaining[id] == 0;
    }
    if (kind == MOVE_ANSWER)
    {
        return id == 1 && !anyAvailable() && order.size() < graph->vertexCount();
    }
    return false;
}

void TopoRunner::apply(int kind, int id)
{
    if (kind == MOVE_VERTEX)
    {
        placed[id] = true;
        order.add(id);
        for (int e = 0; e < graph->edgeCount(); e++)
        {
            if (graph->edgeFrom(e) == id)
            {
                remaining[graph->edgeTo(e)]--;
                eState[e] = VS_DONE;
            }
        }
        markAvailable();
        note = "Scheduled " + name(id) + ". Every task that waited for it now needs one fewer.";
        if (order.size() == graph->vertexCount())
        {
            done = true;
            note += " All tasks are scheduled: this is a valid topological order.";
        }
        return;
    }
    cycleDeclared = true;
    done = true;
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (!placed[v])
        {
            vState[v] = VS_REJECT;
        }
    }
    for (int e = 0; e < graph->edgeCount(); e++)
    {
        if (!placed[graph->edgeFrom(e)] && !placed[graph->edgeTo(e)])
        {
            eState[e] = VS_REJECT;
        }
    }
    note = "Every task that is left still waits for another one: they form a directed cycle.";
}

void TopoRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    int v = firstAvailable();
    if (v >= 0)
    {
        kind = MOVE_VERTEX;
        id = v;
        return;
    }
    kind = MOVE_ANSWER;
    id = 1;
}

int TopoRunner::panelLines() const
{
    return graph->vertexCount() + 2;
}

std::string TopoRunner::panelLine(int i) const
{
    if (i == 0)
    {
        std::string text = "Order so far:";
        for (int k = 0; k < order.size(); k++)
        {
            text += " " + name(order.get(k));
        }
        return text;
    }
    if (i == 1)
    {
        return "Task   in-degree left";
    }
    int v = i - 2;
    std::string text = name(v) + "      " + std::to_string(remaining[v]);
    if (placed[v])
    {
        text += "   (placed #" + std::to_string(1) + ")";
        for (int k = 0; k < order.size(); k++)
        {
            if (order.get(k) == v)
            {
                text = name(v) + "      " + std::to_string(remaining[v]) + "   (placed #" + std::to_string(k + 1) + ")";
            }
        }
    }
    else if (remaining[v] == 0)
    {
        text += "   free";
    }
    return text;
}

std::string TopoRunner::vertexTag(int v) const
{
    if (placed[v])
    {
        for (int k = 0; k < order.size(); k++)
        {
            if (order.get(k) == v)
            {
                return "#" + std::to_string(k + 1);
            }
        }
    }
    return "in:" + std::to_string(remaining[v]);
}

int TopoRunner::answerCount() const
{
    return 1;
}

int TopoRunner::answerValue(int i) const
{
    return 1;
}

std::string TopoRunner::answerLabel(int i) const
{
    return "No valid order";
}

bool TopoRunner::verify(std::string& report) const
{
    if (!done)
    {
        report = "The sort is not finished.";
        return false;
    }
    if (cycleDeclared)
    {
        if (!Validator::hasDirectedCycle(*graph))
        {
            report = "A cycle was reported, but the graph is acyclic.";
            return false;
        }
        report = "The graph really contains a directed cycle.";
        return true;
    }
    return Validator::checkTopologicalOrder(*graph, order, report);
}

std::string TopoRunner::resultText() const
{
    if (cycleDeclared)
    {
        return "No topological order exists: the graph has a directed cycle.";
    }
    std::string text = "A valid order:";
    for (int k = 0; k < order.size(); k++)
    {
        text += " " + name(order.get(k));
    }
    return text;
}

const IntArray& TopoRunner::placedOrder() const
{
    return order;
}

bool TopoRunner::declaredCycle() const
{
    return cycleDeclared;
}

// ====================================================================== Bipartite

BipartiteRunner::BipartiteRunner(const Graph* g)
    : AlgoRunner(g)
{
    restart();
}

std::string BipartiteRunner::title() const
{
    return "Bipartite check (BFS two-colouring)";
}

std::string BipartiteRunner::prompt() const
{
    if (done)
    {
        return "Crew assignment checked.";
    }
    if (phase == PHASE_BFS)
    {
        return "Click the vertex at the FRONT of the queue. Its neighbours join the other group.";
    }
    if (phase == PHASE_EDGE)
    {
        return "Conflict! Click a street whose two ends are in the same group.";
    }
    return "Is the street map bipartite? Choose the answer.";
}

void BipartiteRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    for (int v = 0; v < Graph::MAX_V; v++)
    {
        color[v] = -1;
    }
    queueItems.clear();
    head = 0;
    phase = PHASE_BFS;
    conflictEdge = -1;
    conflictFound = false;
    note = "Two groups, A and B. A start vertex goes to group A.";
    refill();
}

void BipartiteRunner::refill()
{
    while (phase == PHASE_BFS && head >= queueItems.size())
    {
        int next = -1;
        for (int v = 0; v < graph->vertexCount(); v++)
        {
            if (color[v] < 0)
            {
                next = v;
                break;
            }
        }
        if (next < 0)
        {
            phase = PHASE_ANSWER;
            return;
        }
        color[next] = 0;
        queueItems.add(next);
        vState[next] = VS_FRONTIER;
    }
}

int BipartiteRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    if (phase == PHASE_BFS)
    {
        return MASK_VERTEX;
    }
    if (phase == PHASE_EDGE)
    {
        return MASK_EDGE;
    }
    return MASK_ANSWER;
}

bool BipartiteRunner::isLegal(int kind, int id) const
{
    if (done)
    {
        return false;
    }
    if (kind == MOVE_VERTEX)
    {
        return phase == PHASE_BFS && head < queueItems.size() && id == queueItems.get(head);
    }
    if (kind == MOVE_EDGE)
    {
        if (phase != PHASE_EDGE || id < 0 || id >= graph->edgeCount())
        {
            return false;
        }
        int a = graph->edgeFrom(id);
        int b = graph->edgeTo(id);
        return color[a] >= 0 && color[a] == color[b];
    }
    if (kind == MOVE_ANSWER)
    {
        if (phase != PHASE_ANSWER)
        {
            return false;
        }
        if (id == 1)
        {
            return !conflictFound;
        }
        return id == 2 && conflictFound;
    }
    return false;
}

void BipartiteRunner::apply(int kind, int id)
{
    if (kind == MOVE_VERTEX)
    {
        int u = id;
        vState[u] = VS_CURRENT;
        for (int i = 0; i < graph->adjCount(u); i++)
        {
            int e = graph->adjEdge(u, i);
            int w = graph->otherEnd(e, u);
            if (color[w] < 0)
            {
                color[w] = 1 - color[u];
                queueItems.add(w);
                vState[w] = VS_FRONTIER;
                eState[e] = VS_ACCEPT;
            }
            else if (color[w] == color[u])
            {
                conflictFound = true;
                conflictEdge = e;
                eState[e] = VS_REJECT;
                phase = PHASE_EDGE;
                note = name(u) + " and " + name(w) + " are neighbours but both are in group "
                     + std::string(color[u] == 0 ? "A" : "B") + ".";
                return;
            }
        }
        vState[u] = VS_DONE;
        head++;
        note = "Processed " + name(u) + ": its neighbours are in the other group.";
        refill();
        if (phase == PHASE_ANSWER)
        {
            note += " The queue is empty and no conflict was found.";
        }
        return;
    }
    if (kind == MOVE_EDGE)
    {
        eState[id] = VS_REJECT;
        phase = PHASE_ANSWER;
        note = "That street closes an odd cycle, so two groups are impossible.";
        return;
    }
    done = true;
}

void BipartiteRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    if (phase == PHASE_BFS)
    {
        kind = MOVE_VERTEX;
        id = queueItems.get(head);
    }
    else if (phase == PHASE_EDGE)
    {
        kind = MOVE_EDGE;
        id = conflictEdge;
    }
    else
    {
        kind = MOVE_ANSWER;
        id = conflictFound ? 2 : 1;
    }
}

int BipartiteRunner::panelLines() const
{
    return graph->vertexCount() + 2;
}

std::string BipartiteRunner::panelLine(int i) const
{
    if (i == 0)
    {
        std::string text = "Queue:";
        for (int k = head; k < queueItems.size(); k++)
        {
            text += " " + name(queueItems.get(k));
        }
        return text;
    }
    if (i == 1)
    {
        return "Vertex   group";
    }
    int v = i - 2;
    std::string g = "-";
    if (color[v] == 0)
    {
        g = "A";
    }
    else if (color[v] == 1)
    {
        g = "B";
    }
    return name(v) + "        " + g;
}

std::string BipartiteRunner::vertexTag(int v) const
{
    if (color[v] == 0)
    {
        return "A";
    }
    if (color[v] == 1)
    {
        return "B";
    }
    return "";
}

int BipartiteRunner::vertexGroup(int v) const
{
    return color[v];
}

int BipartiteRunner::answerCount() const
{
    return 2;
}

int BipartiteRunner::answerValue(int i) const
{
    return i + 1;
}

std::string BipartiteRunner::answerLabel(int i) const
{
    if (i == 0)
    {
        return "Bipartite";
    }
    return "Not bipartite";
}

bool BipartiteRunner::verify(std::string& report) const
{
    if (!done)
    {
        report = "The check is not finished.";
        return false;
    }
    bool truth = Validator::isBipartiteOracle(*graph);
    if (conflictFound)
    {
        if (truth)
        {
            report = "A conflict was reported, but the graph is bipartite.";
            return false;
        }
        int a = graph->edgeFrom(conflictEdge);
        int b = graph->edgeTo(conflictEdge);
        if (color[a] != color[b])
        {
            report = "The reported street does not join two vertices of the same group.";
            return false;
        }
        report = "The conflicting street joins two vertices of the same group, and the graph really is not bipartite.";
        return true;
    }
    if (!truth)
    {
        report = "The graph is not bipartite, but no conflict was found.";
        return false;
    }
    return Validator::checkBipartite(*graph, color, report);
}

std::string BipartiteRunner::resultText() const
{
    if (conflictFound)
    {
        return "Not bipartite: " + graph->edgeListLine(conflictEdge) + " joins two vertices of the same group (odd cycle).";
    }
    std::string a = "Group A:";
    std::string b = "Group B:";
    for (int v = 0; v < graph->vertexCount(); v++)
    {
        if (color[v] == 0)
        {
            a += " " + name(v);
        }
        else
        {
            b += " " + name(v);
        }
    }
    return a + "   " + b;
}

bool BipartiteRunner::foundConflict() const
{
    return conflictFound;
}

int BipartiteRunner::conflict() const
{
    return conflictEdge;
}

int BipartiteRunner::groupOf(int v) const
{
    return color[v];
}
