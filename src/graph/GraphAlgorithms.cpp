#include "GraphAlgorithms.h"
#include "MinHeap.h"
#include "UnionFind.h"
#include "../common/IntQueue.h"

// ====================================================================== traversal

void GraphAlgorithms::bfs(const Graph& g, int start, IntArray& order, int* layer, int* parentEdge)
{
    order.clear();
    for (int v = 0; v < g.vertexCount(); v++)
    {
        layer[v] = -1;
        parentEdge[v] = -1;
    }
    IntQueue queue;
    layer[start] = 0;
    queue.enqueue(start);
    while (!queue.isEmpty())
    {
        int u = queue.dequeue();
        order.add(u);
        for (int i = 0; i < g.adjCount(u); i++)
        {
            int e = g.adjEdge(u, i);
            int w = g.otherEnd(e, u);
            if (layer[w] == -1)
            {
                layer[w] = layer[u] + 1;
                parentEdge[w] = e;
                queue.enqueue(w);
            }
        }
    }
}

static void dfsVisit(const Graph& g, int u, bool* seen, IntArray& order, int* parentEdge)
{
    seen[u] = true;
    order.add(u);
    for (int i = 0; i < g.adjCount(u); i++)
    {
        int e = g.adjEdge(u, i);
        int w = g.otherEnd(e, u);
        if (!seen[w])
        {
            parentEdge[w] = e;
            dfsVisit(g, w, seen, order, parentEdge);
        }
    }
}

void GraphAlgorithms::dfs(const Graph& g, int start, IntArray& order, int* parentEdge)
{
    order.clear();
    bool seen[Graph::MAX_V];
    for (int v = 0; v < g.vertexCount(); v++)
    {
        seen[v] = false;
        parentEdge[v] = -1;
    }
    dfsVisit(g, start, seen, order, parentEdge);
}

int GraphAlgorithms::components(const Graph& g, int* component)
{
    int n = g.vertexCount();
    for (int v = 0; v < n; v++)
    {
        component[v] = -1;
    }
    int count = 0;
    for (int s = 0; s < n; s++)
    {
        if (component[s] != -1)
        {
            continue;
        }
        IntQueue queue;
        component[s] = count;
        queue.enqueue(s);
        while (!queue.isEmpty())
        {
            int u = queue.dequeue();
            for (int i = 0; i < g.adjCount(u); i++)
            {
                int w = g.otherEnd(g.adjEdge(u, i), u);
                if (component[w] == -1)
                {
                    component[w] = count;
                    queue.enqueue(w);
                }
            }
        }
        count++;
    }
    return count;
}

bool GraphAlgorithms::hasCycleUndirected(const Graph& g)
{
    UnionFind sets(g.vertexCount());
    for (int e = 0; e < g.edgeCount(); e++)
    {
        if (!sets.unite(g.edgeFrom(e), g.edgeTo(e)))
        {
            return true;
        }
    }
    return false;
}

// ====================================================================== shortest paths

bool GraphAlgorithms::dijkstra(const Graph& g, int src, int* dist, int* parentEdge)
{
    if (g.hasNegativeWeight())
    {
        return false;
    }
    int n = g.vertexCount();
    for (int v = 0; v < n; v++)
    {
        dist[v] = Graph::INF;
        parentEdge[v] = -1;
    }
    MinHeap heap;
    dist[src] = 0;
    heap.push(0, src);
    int d = 0;
    int u = 0;
    while (heap.popMin(d, u))
    {
        if (d > dist[u])
        {
            continue;        // an old entry: u was already improved
        }
        for (int i = 0; i < g.adjCount(u); i++)
        {
            int e = g.adjEdge(u, i);
            int w = g.otherEnd(e, u);
            int candidate = d + g.edgeWeight(e);
            if (candidate < dist[w])
            {
                dist[w] = candidate;
                parentEdge[w] = e;
                heap.push(candidate, w);
            }
        }
    }
    return true;
}

int GraphAlgorithms::bellmanFord(const Graph& g, int src, int* dist, int* parentEdge)
{
    int n = g.vertexCount();
    for (int v = 0; v < n; v++)
    {
        dist[v] = Graph::INF;
        parentEdge[v] = -1;
    }
    dist[src] = 0;
    for (int round = 0; round < n; round++)
    {
        bool changed = false;
        for (int e = 0; e < g.edgeCount(); e++)
        {
            int a = g.edgeFrom(e);
            int b = g.edgeTo(e);
            int w = g.edgeWeight(e);
            if (dist[a] < Graph::INF && dist[a] + w < dist[b])
            {
                if (round == n - 1)
                {
                    return BF_NEGATIVE_CYCLE;
                }
                dist[b] = dist[a] + w;
                parentEdge[b] = e;
                changed = true;
            }
            if (!g.edgeDirected(e) && dist[b] < Graph::INF && dist[b] + w < dist[a])
            {
                if (round == n - 1)
                {
                    return BF_NEGATIVE_CYCLE;
                }
                dist[a] = dist[b] + w;
                parentEdge[a] = e;
                changed = true;
            }
        }
        if (!changed)
        {
            break;
        }
    }
    return BF_OK;
}

// ====================================================================== spanning trees

int GraphAlgorithms::kruskal(const Graph& g, IntArray& edges, bool& spanning)
{
    edges.clear();
    int m = g.edgeCount();
    int sorted[Graph::MAX_E];
    for (int i = 0; i < m; i++)
    {
        sorted[i] = i;
    }
    // insertion sort by (weight, id): nondecreasing weight order
    for (int i = 1; i < m; i++)
    {
        int e = sorted[i];
        int j = i - 1;
        while (j >= 0)
        {
            int f = sorted[j];
            bool bigger = (g.edgeWeight(f) > g.edgeWeight(e)) || (g.edgeWeight(f) == g.edgeWeight(e) && f > e);
            if (!bigger)
            {
                break;
            }
            sorted[j + 1] = f;
            j--;
        }
        sorted[j + 1] = e;
    }
    UnionFind sets(g.vertexCount());
    int total = 0;
    for (int i = 0; i < m; i++)
    {
        int e = sorted[i];
        if (sets.unite(g.edgeFrom(e), g.edgeTo(e)))
        {
            edges.add(e);
            total += g.edgeWeight(e);
        }
    }
    spanning = (edges.size() == g.vertexCount() - 1);
    return total;
}

int GraphAlgorithms::prim(const Graph& g, int start, IntArray& edges)
{
    edges.clear();
    bool inTree[Graph::MAX_V];
    for (int v = 0; v < g.vertexCount(); v++)
    {
        inTree[v] = false;
    }
    MinHeap heap;
    inTree[start] = true;
    for (int i = 0; i < g.adjCount(start); i++)
    {
        int e = g.adjEdge(start, i);
        heap.push(g.edgeWeight(e), e);
    }
    int total = 0;
    int w = 0;
    int e = 0;
    while (heap.popMin(w, e))
    {
        int a = g.edgeFrom(e);
        int b = g.edgeTo(e);
        int next = -1;
        if (inTree[a] && !inTree[b])
        {
            next = b;
        }
        else if (inTree[b] && !inTree[a])
        {
            next = a;
        }
        if (next == -1)
        {
            continue;
        }
        inTree[next] = true;
        edges.add(e);
        total += w;
        for (int i = 0; i < g.adjCount(next); i++)
        {
            int f = g.adjEdge(next, i);
            int other = g.otherEnd(f, next);
            if (!inTree[other])
            {
                heap.push(g.edgeWeight(f), f);
            }
        }
    }
    return total;
}

// ====================================================================== order and colouring

bool GraphAlgorithms::topologicalSort(const Graph& g, IntArray& order)
{
    order.clear();
    int n = g.vertexCount();
    int indegree[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        indegree[v] = 0;
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        indegree[g.edgeTo(e)]++;
    }
    IntQueue queue;
    for (int v = 0; v < n; v++)
    {
        if (indegree[v] == 0)
        {
            queue.enqueue(v);
        }
    }
    while (!queue.isEmpty())
    {
        int u = queue.dequeue();
        order.add(u);
        for (int i = 0; i < g.adjCount(u); i++)
        {
            int w = g.otherEnd(g.adjEdge(u, i), u);
            indegree[w]--;
            if (indegree[w] == 0)
            {
                queue.enqueue(w);
            }
        }
    }
    return order.size() == n;
}

bool GraphAlgorithms::bipartite(const Graph& g, int* color, int& conflictEdge)
{
    int n = g.vertexCount();
    conflictEdge = -1;
    for (int v = 0; v < n; v++)
    {
        color[v] = -1;
    }
    for (int s = 0; s < n; s++)
    {
        if (color[s] != -1)
        {
            continue;
        }
        IntQueue queue;
        color[s] = 0;
        queue.enqueue(s);
        while (!queue.isEmpty())
        {
            int u = queue.dequeue();
            for (int i = 0; i < g.adjCount(u); i++)
            {
                int e = g.adjEdge(u, i);
                int w = g.otherEnd(e, u);
                if (color[w] == -1)
                {
                    color[w] = 1 - color[u];
                    queue.enqueue(w);
                }
                else if (color[w] == color[u])
                {
                    conflictEdge = e;
                    return false;
                }
            }
        }
    }
    return true;
}

// ====================================================================== bridges and articulation points

static void cutsVisit(const Graph& g, int u, int parentEdge, int& timer, int* disc, int* low, bool* articulation, bool* bridge)
{
    disc[u] = timer;
    low[u] = timer;
    timer++;
    int children = 0;
    for (int i = 0; i < g.adjCount(u); i++)
    {
        int e = g.adjEdge(u, i);
        if (e == parentEdge)
        {
            continue;
        }
        int w = g.otherEnd(e, u);
        if (disc[w] == -1)
        {
            children++;
            cutsVisit(g, w, e, timer, disc, low, articulation, bridge);
            if (low[w] < low[u])
            {
                low[u] = low[w];
            }
            if (low[w] > disc[u])
            {
                bridge[e] = true;
            }
            if (parentEdge != -1 && low[w] >= disc[u])
            {
                articulation[u] = true;
            }
        }
        else if (disc[w] < low[u])
        {
            low[u] = disc[w];
        }
    }
    if (parentEdge == -1 && children >= 2)
    {
        articulation[u] = true;
    }
}

void GraphAlgorithms::cuts(const Graph& g, bool* articulation, bool* bridge)
{
    int n = g.vertexCount();
    int disc[Graph::MAX_V];
    int low[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        disc[v] = -1;
        low[v] = -1;
        articulation[v] = false;
    }
    for (int e = 0; e < g.edgeCount(); e++)
    {
        bridge[e] = false;
    }
    int timer = 0;
    for (int v = 0; v < n; v++)
    {
        if (disc[v] == -1)
        {
            cutsVisit(g, v, -1, timer, disc, low, articulation, bridge);
        }
    }
}

// ====================================================================== maximum flow

int GraphAlgorithms::maxFlow(const Graph& g, int s, int t, int* flow, bool* sourceSide)
{
    int n = g.vertexCount();
    int m = g.edgeCount();
    for (int e = 0; e < m; e++)
    {
        flow[e] = 0;
    }
    int value = 0;
    while (true)
    {
        // BFS over residual arcs: forward if flow < capacity, backward if flow > 0
        int prevVertex[Graph::MAX_V];
        int prevEdge[Graph::MAX_V];
        bool prevForward[Graph::MAX_V];
        bool seen[Graph::MAX_V];
        for (int v = 0; v < n; v++)
        {
            seen[v] = false;
            prevVertex[v] = -1;
            prevEdge[v] = -1;
            prevForward[v] = true;
        }
        IntQueue queue;
        seen[s] = true;
        queue.enqueue(s);
        while (!queue.isEmpty() && !seen[t])
        {
            int u = queue.dequeue();
            for (int e = 0; e < m; e++)
            {
                if (g.edgeFrom(e) == u && !seen[g.edgeTo(e)] && flow[e] < g.edgeCapacity(e))
                {
                    int w = g.edgeTo(e);
                    seen[w] = true;
                    prevVertex[w] = u;
                    prevEdge[w] = e;
                    prevForward[w] = true;
                    queue.enqueue(w);
                }
                else if (g.edgeTo(e) == u && !seen[g.edgeFrom(e)] && flow[e] > 0)
                {
                    int w = g.edgeFrom(e);
                    seen[w] = true;
                    prevVertex[w] = u;
                    prevEdge[w] = e;
                    prevForward[w] = false;
                    queue.enqueue(w);
                }
            }
        }
        if (!seen[t])
        {
            for (int v = 0; v < n; v++)
            {
                sourceSide[v] = seen[v];
            }
            return value;
        }
        // bottleneck along the path, then augment
        int bottleneck = Graph::INF;
        int v = t;
        while (v != s)
        {
            int e = prevEdge[v];
            int room = prevForward[v] ? (g.edgeCapacity(e) - flow[e]) : flow[e];
            if (room < bottleneck)
            {
                bottleneck = room;
            }
            v = prevVertex[v];
        }
        v = t;
        while (v != s)
        {
            int e = prevEdge[v];
            if (prevForward[v])
            {
                flow[e] += bottleneck;
            }
            else
            {
                flow[e] -= bottleneck;
            }
            v = prevVertex[v];
        }
        value += bottleneck;
    }
}
