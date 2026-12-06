#include "Validator.h"

// ------------------------------------------------------------------ helpers

static bool arcExists(const Graph& g, int e, int u, int v)
{
    // can you travel u -> v along edge e ?
    if (g.edgeFrom(e) == u && g.edgeTo(e) == v)
    {
        return true;
    }
    if (!g.edgeDirected(e) && g.edgeFrom(e) == v && g.edgeTo(e) == u)
    {
        return true;
    }
    return false;
}

// ------------------------------------------------------------------ traversal

bool Validator::checkTraversal(const Graph& g, int start, const IntArray& order, const int* parentEdge, std::string& why)
{
    int n = g.vertexCount();
    bool seen[Graph::MAX_V];
    for (int i = 0; i < n; i++)
    {
        seen[i] = false;
    }
    if (order.size() == 0 || order.get(0) != start)
    {
        why = "the traversal must start at the start vertex";
        return false;
    }
    for (int i = 0; i < order.size(); i++)
    {
        int v = order.get(i);
        if (v < 0 || v >= n)
        {
            why = "a visited vertex does not exist";
            return false;
        }
        if (seen[v])
        {
            why = "a vertex was visited twice";
            return false;
        }
        if (i > 0)
        {
            int e = parentEdge[v];
            if (e < 0 || e >= g.edgeCount())
            {
                why = "a parent link is not an edge";
                return false;
            }
            int p = g.otherEnd(e, v);
            if (!seen[p] || !arcExists(g, e, p, v))
            {
                why = "a parent link does not match a real street";
                return false;
            }
        }
        seen[v] = true;
    }
    // every vertex reachable from start must have been visited (reachability by plain relaxation)
    bool reach[Graph::MAX_V];
    for (int i = 0; i < n; i++)
    {
        reach[i] = false;
    }
    reach[start] = true;
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int e = 0; e < g.edgeCount(); e++)
        {
            int a = g.edgeFrom(e);
            int b = g.edgeTo(e);
            if (reach[a] && !reach[b])
            {
                reach[b] = true;
                changed = true;
            }
            if (!g.edgeDirected(e) && reach[b] && !reach[a])
            {
                reach[a] = true;
                changed = true;
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (reach[i] && !seen[i])
        {
            why = "a reachable vertex was not visited";
            return false;
        }
        if (!reach[i] && seen[i])
        {
            why = "an unreachable vertex was visited";
            return false;
        }
    }
    return true;
}

bool Validator::checkBfsLayers(const Graph& g, int start, const IntArray& order, const int* layer, std::string& why)
{
    int n = g.vertexCount();
    int best[Graph::MAX_V];
    for (int i = 0; i < n; i++)
    {
        best[i] = Graph::INF;
    }
    best[start] = 0;
    for (int round = 0; round < n; round++)
    {
        for (int e = 0; e < g.edgeCount(); e++)
        {
            int a = g.edgeFrom(e);
            int b = g.edgeTo(e);
            if (best[a] < Graph::INF && best[a] + 1 < best[b])
            {
                best[b] = best[a] + 1;
            }
            if (!g.edgeDirected(e) && best[b] < Graph::INF && best[b] + 1 < best[a])
            {
                best[a] = best[b] + 1;
            }
        }
    }
    for (int i = 0; i < order.size(); i++)
    {
        int v = order.get(i);
        if (layer[v] != best[v])
        {
            why = "a BFS layer is not the minimum number of streets";
            return false;
        }
        if (i > 0 && layer[order.get(i - 1)] > layer[v])
        {
            why = "BFS visited a deeper layer before a shallower one";
            return false;
        }
    }
    return true;
}

bool Validator::checkDfsTree(const Graph& g, int start, const IntArray& order, const int* parentEdge, std::string& why)
{
    if (!checkTraversal(g, start, order, parentEdge, why))
    {
        return false;
    }
    if (g.isDirected())
    {
        return true;
    }
    int n = g.vertexCount();
    // In an undirected DFS every non-tree edge joins an ancestor and a descendant.
    for (int e = 0; e < g.edgeCount(); e++)
    {
        int a = g.edgeFrom(e);
        int b = g.edgeTo(e);
        bool aSeen = false;
        bool bSeen = false;
        for (int i = 0; i < order.size(); i++)
        {
            if (order.get(i) == a)
            {
                aSeen = true;
            }
            if (order.get(i) == b)
            {
                bSeen = true;
            }
        }
        if (!aSeen || !bSeen)
        {
            continue;
        }
        if (parentEdge[a] == e || parentEdge[b] == e)
        {
            continue;
        }
        bool aAboveB = false;
        int cur = b;
        int guard = 0;
        while (guard < n)
        {
            if (cur == a)
            {
                aAboveB = true;
                break;
            }
            if (cur == start || parentEdge[cur] < 0)
            {
                break;
            }
            cur = g.otherEnd(parentEdge[cur], cur);
            guard++;
        }
        bool bAboveA = false;
        cur = a;
        guard = 0;
        while (guard < n)
        {
            if (cur == b)
            {
                bAboveA = true;
                break;
            }
            if (cur == start || parentEdge[cur] < 0)
            {
                break;
            }
            cur = g.otherEnd(parentEdge[cur], cur);
            guard++;
        }
        if (!aAboveB && !bAboveA)
        {
            why = "a non-tree edge joins two branches (not a DFS tree)";
            return false;
        }
    }
    return true;
}

// ------------------------------------------------------------------ shortest paths

bool Validator::floydDistances(const Graph& g, int src, int* dist)
{
    int n = g.vertexCount();
    int d[Graph::MAX_V][Graph::MAX_V];
    const int LOW = -100000000;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            d[i][j] = Graph::INF;
        }
        d[i][i] = 0;
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        int a = g.edgeFrom(e);
        int b = g.edgeTo(e);
        int w = g.edgeWeight(e);
        if (w < d[a][b])
        {
            d[a][b] = w;
        }
        if (!g.edgeDirected(e) && w < d[b][a])
        {
            d[b][a] = w;
        }
    }
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (d[i][k] < Graph::INF && d[k][j] < Graph::INF)
                {
                    int through = d[i][k] + d[k][j];
                    if (through < LOW)
                    {
                        through = LOW;
                    }
                    if (through < d[i][j])
                    {
                        d[i][j] = through;
                    }
                }
            }
        }
    }
    bool negativeCycle = false;
    for (int v = 0; v < n; v++)
    {
        if (d[src][v] < Graph::INF && d[v][v] < 0)
        {
            negativeCycle = true;
        }
    }
    for (int v = 0; v < n; v++)
    {
        dist[v] = d[src][v];
    }
    return negativeCycle;
}

bool Validator::checkPath(const Graph& g, const IntArray& vertices, int expectedCost, std::string& why)
{
    int total = 0;
    for (int i = 0; i + 1 < vertices.size(); i++)
    {
        int a = vertices.get(i);
        int b = vertices.get(i + 1);
        int best = Graph::INF;
        for (int e = 0; e < g.edgeCount(); e++)
        {
            if (arcExists(g, e, a, b) && g.edgeWeight(e) < best)
            {
                best = g.edgeWeight(e);
            }
        }
        if (best == Graph::INF)
        {
            why = "the route uses a street that does not exist";
            return false;
        }
        total += best;
    }
    if (total != expectedCost)
    {
        why = "the route cost does not match the reported cost";
        return false;
    }
    return true;
}

bool Validator::checkShortestPaths(const Graph& g, int src, const int* dist, const int* parentEdge, std::string& why)
{
    int n = g.vertexCount();
    int oracle[Graph::MAX_V];
    bool negative = floydDistances(g, src, oracle);
    if (negative)
    {
        why = "the graph has a negative cycle, so shortest paths are not defined";
        return false;
    }
    for (int v = 0; v < n; v++)
    {
        if (dist[v] != oracle[v])
        {
            why = "a distance differs from the Floyd-Warshall distance";
            return false;
        }
        if (dist[v] >= Graph::INF || v == src)
        {
            continue;
        }
        // rebuild the path from the parent links and add up the weights
        int total = 0;
        int cur = v;
        int guard = 0;
        while (cur != src)
        {
            int e = parentEdge[cur];
            if (e < 0 || e >= g.edgeCount() || guard > n)
            {
                why = "a parent link is broken";
                return false;
            }
            int p = g.otherEnd(e, cur);
            if (!arcExists(g, e, p, cur))
            {
                why = "a parent link goes against a one-way street";
                return false;
            }
            total += g.edgeWeight(e);
            cur = p;
            guard++;
        }
        if (total != dist[v])
        {
            why = "the weight of the rebuilt path is not the reported distance";
            return false;
        }
    }
    return true;
}

bool Validator::checkBellmanFord(const Graph& g, int src, const int* dist, bool negativeCycleReported, std::string& why)
{
    int oracle[Graph::MAX_V];
    bool negative = floydDistances(g, src, oracle);
    if (negative != negativeCycleReported)
    {
        why = "the negative-cycle answer differs from the Floyd-Warshall check";
        return false;
    }
    if (!negative)
    {
        for (int v = 0; v < g.vertexCount(); v++)
        {
            if (dist[v] != oracle[v])
            {
                why = "a distance differs from the Floyd-Warshall distance";
                return false;
            }
        }
    }
    return true;
}

// ------------------------------------------------------------------ spanning trees

int Validator::treeWeight(const Graph& g, const IntArray& edges)
{
    int total = 0;
    for (int i = 0; i < edges.size(); i++)
    {
        total += g.edgeWeight(edges.get(i));
    }
    return total;
}

// weight of the heaviest edge on the tree path a..b, or -1 when a and b are not connected
static int heaviestOnTreePath(const Graph& g, const IntArray& tree, int a, int b, bool& connected)
{
    int n = g.vertexCount();
    int best[Graph::MAX_V];
    bool seen[Graph::MAX_V];
    for (int i = 0; i < n; i++)
    {
        seen[i] = false;
        best[i] = -1;
    }
    seen[a] = true;
    best[a] = -1000000000;
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < tree.size(); i++)
        {
            int e = tree.get(i);
            int u = g.edgeFrom(e);
            int v = g.edgeTo(e);
            int w = g.edgeWeight(e);
            if (seen[u] && !seen[v])
            {
                seen[v] = true;
                best[v] = (best[u] > w) ? best[u] : w;
                changed = true;
            }
            else if (seen[v] && !seen[u])
            {
                seen[u] = true;
                best[u] = (best[v] > w) ? best[v] : w;
                changed = true;
            }
        }
    }
    connected = seen[b];
    return best[b];
}

bool Validator::checkSpanningTree(const Graph& g, const IntArray& edges, std::string& why)
{
    int n = g.vertexCount();
    int m = edges.size();
    bool inTree[Graph::MAX_E];
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        inTree[e] = false;
    }
    for (int i = 0; i < m; i++)
    {
        int e = edges.get(i);
        if (e < 0 || e >= g.edgeCount() || inTree[e])
        {
            why = "an edge is missing or used twice";
            return false;
        }
        inTree[e] = true;
    }
    // acyclic: build the forest edge by edge with plain flood fill (no Union-Find here)
    IntArray built;
    for (int i = 0; i < m; i++)
    {
        int e = edges.get(i);
        bool joined = false;
        heaviestOnTreePath(g, built, g.edgeFrom(e), g.edgeTo(e), joined);
        if (joined)
        {
            why = "the selected edges contain a cycle";
            return false;
        }
        built.add(e);
    }
    // the graph's own components
    int graphComponents = componentCount(g, -1, -1);
    if (m != n - graphComponents)
    {
        why = "wrong number of edges: a spanning tree/forest has V - components edges";
        return false;
    }
    // connectivity: every graph edge must have both ends connected inside the tree
    for (int e = 0; e < g.edgeCount(); e++)
    {
        bool joined = false;
        heaviestOnTreePath(g, built, g.edgeFrom(e), g.edgeTo(e), joined);
        if (!joined)
        {
            why = "the selected edges do not connect the graph";
            return false;
        }
    }
    // cycle property: no outside edge is lighter than the heaviest edge on its tree path
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (inTree[e])
        {
            continue;
        }
        bool joined = false;
        int heaviest = heaviestOnTreePath(g, built, g.edgeFrom(e), g.edgeTo(e), joined);
        if (joined && g.edgeWeight(e) < heaviest)
        {
            why = "an unused edge is lighter than an edge of the tree: not minimum";
            return false;
        }
    }
    return true;
}

int Validator::bruteForceMstWeight(const Graph& g)
{
    int n = g.vertexCount();
    int m = g.edgeCount();
    if (m > 20)
    {
        return -1;
    }
    int components = componentCount(g, -1, -1);
    int need = n - components;
    int best = Graph::INF;
    for (int mask = 0; mask < (1 << m); mask++)
    {
        int count = 0;
        int total = 0;
        for (int e = 0; e < m; e++)
        {
            if (mask & (1 << e))
            {
                count++;
                total += g.edgeWeight(e);
            }
        }
        if (count != need || total >= best)
        {
            continue;
        }
        IntArray chosen;
        for (int e = 0; e < m; e++)
        {
            if (mask & (1 << e))
            {
                chosen.add(e);
            }
        }
        // spanning forest = acyclic with V - components edges
        IntArray built;
        bool acyclic = true;
        for (int i = 0; i < chosen.size() && acyclic; i++)
        {
            int e = chosen.get(i);
            bool joined = false;
            heaviestOnTreePath(g, built, g.edgeFrom(e), g.edgeTo(e), joined);
            if (joined)
            {
                acyclic = false;
            }
            built.add(e);
        }
        if (acyclic)
        {
            best = total;
        }
    }
    return best;
}

// ------------------------------------------------------------------ order and colouring

bool Validator::checkTopologicalOrder(const Graph& g, const IntArray& order, std::string& why)
{
    int n = g.vertexCount();
    if (order.size() != n)
    {
        why = "the order does not contain every vertex exactly once";
        return false;
    }
    int position[Graph::MAX_V];
    for (int i = 0; i < n; i++)
    {
        position[i] = -1;
    }
    for (int i = 0; i < n; i++)
    {
        int v = order.get(i);
        if (v < 0 || v >= n || position[v] != -1)
        {
            why = "a vertex is missing or repeated in the order";
            return false;
        }
        position[v] = i;
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (position[g.edgeFrom(e)] > position[g.edgeTo(e)])
        {
            why = "an edge u -> v has v before u";
            return false;
        }
    }
    return true;
}

static bool cycleFrom(const Graph& g, int v, int* colour)
{
    colour[v] = 1;
    for (int i = 0; i < g.adjCount(v); i++)
    {
        int w = g.otherEnd(g.adjEdge(v, i), v);
        if (colour[w] == 1)
        {
            return true;
        }
        if (colour[w] == 0 && cycleFrom(g, w, colour))
        {
            return true;
        }
    }
    colour[v] = 2;
    return false;
}

bool Validator::hasDirectedCycle(const Graph& g)
{
    int colour[Graph::MAX_V];
    for (int i = 0; i < Graph::MAX_V; i++)
    {
        colour[i] = 0;
    }
    for (int v = 0; v < g.vertexCount(); v++)
    {
        if (colour[v] == 0 && cycleFrom(g, v, colour))
        {
            return true;
        }
    }
    return false;
}

bool Validator::checkBipartite(const Graph& g, const int* color, std::string& why)
{
    for (int v = 0; v < g.vertexCount(); v++)
    {
        if (color[v] != 0 && color[v] != 1)
        {
            why = "a vertex has no group";
            return false;
        }
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (color[g.edgeFrom(e)] == color[g.edgeTo(e)])
        {
            why = "a street joins two vertices of the same group";
            return false;
        }
    }
    return true;
}

static bool colourFrom(const Graph& g, int v, int c, int* colour)
{
    colour[v] = c;
    for (int i = 0; i < g.adjCount(v); i++)
    {
        int w = g.otherEnd(g.adjEdge(v, i), v);
        if (colour[w] == -1)
        {
            if (!colourFrom(g, w, 1 - c, colour))
            {
                return false;
            }
        }
        else if (colour[w] == c)
        {
            return false;
        }
    }
    return true;
}

bool Validator::isBipartiteOracle(const Graph& g)
{
    int colour[Graph::MAX_V];
    for (int i = 0; i < Graph::MAX_V; i++)
    {
        colour[i] = -1;
    }
    for (int v = 0; v < g.vertexCount(); v++)
    {
        if (colour[v] == -1 && !colourFrom(g, v, 0, colour))
        {
            return false;
        }
    }
    return true;
}

// ------------------------------------------------------------------ cut vertices and bridges

int Validator::componentCount(const Graph& g, int skipVertex, int skipEdge)
{
    int n = g.vertexCount();
    int label[Graph::MAX_V];
    for (int i = 0; i < n; i++)
    {
        label[i] = -1;
    }
    int count = 0;
    for (int s = 0; s < n; s++)
    {
        if (s == skipVertex || label[s] != -1)
        {
            continue;
        }
        label[s] = count;
        bool changed = true;
        while (changed)
        {
            changed = false;
            for (int e = 0; e < g.edgeCount(); e++)
            {
                if (e == skipEdge)
                {
                    continue;
                }
                int a = g.edgeFrom(e);
                int b = g.edgeTo(e);
                if (a == skipVertex || b == skipVertex)
                {
                    continue;
                }
                if (label[a] == count && label[b] == -1)
                {
                    label[b] = count;
                    changed = true;
                }
                if (label[b] == count && label[a] == -1)
                {
                    label[a] = count;
                    changed = true;
                }
            }
        }
        count++;
    }
    return count;
}

bool Validator::isCutVertex(const Graph& g, int v)
{
    int before = componentCount(g, -1, -1);
    int after = componentCount(g, v, -1);
    // removing v removes its own component when it is alone, so compare with before
    // (an isolated vertex gives after = before - 1, which is not a cut vertex)
    return after > before;
}

bool Validator::isBridgeEdge(const Graph& g, int e)
{
    return componentCount(g, -1, e) > componentCount(g, -1, -1);
}

bool Validator::checkCuts(const Graph& g, const bool* cutVertex, const bool* bridge, std::string& why)
{
    for (int v = 0; v < g.vertexCount(); v++)
    {
        if (cutVertex[v] != isCutVertex(g, v))
        {
            why = "a vertex is wrongly marked or missed by remove-and-recount";
            return false;
        }
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (bridge[e] != isBridgeEdge(g, e))
        {
            why = "an edge is wrongly marked or missed by remove-and-recount";
            return false;
        }
    }
    return true;
}

// ------------------------------------------------------------------ maximum flow

bool Validator::checkFlow(const Graph& g, int s, int t, const int* flow, int value, const bool* sourceSide, std::string& why)
{
    int n = g.vertexCount();
    int net[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        net[v] = 0;
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (flow[e] < 0 || flow[e] > g.edgeCapacity(e))
        {
            why = "a flow value breaks the capacity of its street";
            return false;
        }
        net[g.edgeFrom(e)] += flow[e];
        net[g.edgeTo(e)] -= flow[e];
    }
    for (int v = 0; v < n; v++)
    {
        if (v != s && v != t && net[v] != 0)
        {
            why = "flow is not conserved at an inner vertex";
            return false;
        }
    }
    if (net[s] != value || net[t] != -value)
    {
        why = "the flow leaving the source is not the reported value";
        return false;
    }
    if (!sourceSide[s] || sourceSide[t])
    {
        why = "the cut must contain the source and not the sink";
        return false;
    }
    int cut = 0;
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (sourceSide[g.edgeFrom(e)] && !sourceSide[g.edgeTo(e)])
        {
            cut += g.edgeCapacity(e);
        }
    }
    if (cut != value)
    {
        why = "the capacity of the reported cut is not the flow value";
        return false;
    }
    if (bruteForceMinCut(g, s, t) != value)
    {
        why = "the flow value is not the minimum cut found by brute force";
        return false;
    }
    return true;
}

int Validator::bruteForceMinCut(const Graph& g, int s, int t)
{
    int n = g.vertexCount();
    int best = Graph::INF;
    for (int mask = 0; mask < (1 << n); mask++)
    {
        if (!(mask & (1 << s)) || (mask & (1 << t)))
        {
            continue;
        }
        int cut = 0;
        for (int e = 0; e < g.edgeCount(); e++)
        {
            bool fromIn = (mask & (1 << g.edgeFrom(e))) != 0;
            bool toIn = (mask & (1 << g.edgeTo(e))) != 0;
            if (fromIn && !toIn)
            {
                cut += g.edgeCapacity(e);
            }
        }
        if (cut < best)
        {
            best = cut;
        }
    }
    return best;
}
