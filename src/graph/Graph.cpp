#include "Graph.h"

Graph::Graph()
{
    vCount = 0;
    eCount = 0;
}

Graph::Graph(const Graph& other)
{
    vCount = 0;
    eCount = 0;
    *this = other;
}

Graph& Graph::operator=(const Graph& other)
{
    if (this == &other)
    {
        return *this;
    }
    vCount = other.vCount;
    eCount = other.eCount;
    for (int i = 0; i < vCount; i++)
    {
        labels[i] = other.labels[i];
        xs[i] = other.xs[i];
        ys[i] = other.ys[i];
        adj[i] = other.adj[i];
    }
    for (int i = 0; i < eCount; i++)
    {
        fromV[i] = other.fromV[i];
        toV[i] = other.toV[i];
        weights[i] = other.weights[i];
        capacities[i] = other.capacities[i];
        directedFlag[i] = other.directedFlag[i];
    }
    return *this;
}

void Graph::clear()
{
    for (int i = 0; i < vCount; i++)
    {
        adj[i].clear();
    }
    vCount = 0;
    eCount = 0;
}

int Graph::addVertex(const std::string& label, int x, int y)
{
    if (vCount >= MAX_V)
    {
        return -1;
    }
    labels[vCount] = label;
    xs[vCount] = x;
    ys[vCount] = y;
    adj[vCount].clear();
    vCount++;
    return vCount - 1;
}

int Graph::addEdge(int from, int to, int weight, int capacity, bool directed)
{
    if (eCount >= MAX_E)
    {
        return -1;
    }
    if (from < 0 || from >= vCount || to < 0 || to >= vCount || from == to)
    {
        return -1;
    }
    fromV[eCount] = from;
    toV[eCount] = to;
    weights[eCount] = weight;
    capacities[eCount] = capacity;
    directedFlag[eCount] = directed;
    adj[from].add(eCount);
    if (!directed)
    {
        adj[to].add(eCount);
    }
    eCount++;
    return eCount - 1;
}

void Graph::sortAdjacency(int v)
{
    // insertion sort by (other end, edge id)
    int n = adj[v].size();
    for (int i = 1; i < n; i++)
    {
        int e = adj[v].get(i);
        int j = i - 1;
        while (j >= 0)
        {
            int f = adj[v].get(j);
            int ef = otherEnd(f, v);
            int ee = otherEnd(e, v);
            bool bigger = (ef > ee) || (ef == ee && f > e);
            if (!bigger)
            {
                break;
            }
            adj[v].set(j + 1, f);
            j--;
        }
        adj[v].set(j + 1, e);
    }
}

void Graph::finish()
{
    for (int v = 0; v < vCount; v++)
    {
        sortAdjacency(v);
    }
}

int Graph::vertexCount() const
{
    return vCount;
}

int Graph::edgeCount() const
{
    return eCount;
}

const std::string& Graph::label(int v) const
{
    return labels[v];
}

int Graph::x(int v) const
{
    return xs[v];
}

int Graph::y(int v) const
{
    return ys[v];
}

int Graph::edgeFrom(int e) const
{
    return fromV[e];
}

int Graph::edgeTo(int e) const
{
    return toV[e];
}

int Graph::edgeWeight(int e) const
{
    return weights[e];
}

int Graph::edgeCapacity(int e) const
{
    return capacities[e];
}

bool Graph::edgeDirected(int e) const
{
    return directedFlag[e];
}

int Graph::otherEnd(int e, int v) const
{
    if (fromV[e] == v)
    {
        return toV[e];
    }
    return fromV[e];
}

int Graph::adjCount(int v) const
{
    return adj[v].size();
}

int Graph::adjEdge(int v, int i) const
{
    return adj[v].get(i);
}

int Graph::outDegree(int v) const
{
    return adj[v].size();
}

int Graph::inDegree(int v) const
{
    int count = 0;
    for (int e = 0; e < eCount; e++)
    {
        if (directedFlag[e])
        {
            if (toV[e] == v)
            {
                count++;
            }
        }
        else
        {
            if (toV[e] == v || fromV[e] == v)
            {
                count++;
            }
        }
    }
    return count;
}

int Graph::degree(int v) const
{
    if (isDirected())
    {
        return outDegree(v) + inDegree(v);
    }
    return adj[v].size();
}

bool Graph::isDirected() const
{
    for (int e = 0; e < eCount; e++)
    {
        if (directedFlag[e])
        {
            return true;
        }
    }
    return false;
}

bool Graph::hasNegativeWeight() const
{
    for (int e = 0; e < eCount; e++)
    {
        if (weights[e] < 0)
        {
            return true;
        }
    }
    return false;
}

int Graph::edgeBetween(int a, int b) const
{
    for (int i = 0; i < adj[a].size(); i++)
    {
        int e = adj[a].get(i);
        if (otherEnd(e, a) == b)
        {
            return e;
        }
    }
    return -1;
}

int Graph::matrixEntry(int a, int b) const
{
    if (edgeBetween(a, b) >= 0)
    {
        return 1;
    }
    return 0;
}

std::string Graph::adjacencyListLine(int v) const
{
    std::string line = labels[v] + ": ";
    for (int i = 0; i < adj[v].size(); i++)
    {
        int e = adj[v].get(i);
        if (i > 0)
        {
            line += ", ";
        }
        line += labels[otherEnd(e, v)];
    }
    if (adj[v].size() == 0)
    {
        line += "-";
    }
    return line;
}

std::string Graph::matrixHeader() const
{
    std::string line = "   ";
    for (int v = 0; v < vCount; v++)
    {
        line += labels[v].substr(0, 1) + " ";
    }
    return line;
}

std::string Graph::matrixRow(int v) const
{
    std::string line = labels[v].substr(0, 1) + "  ";
    for (int w = 0; w < vCount; w++)
    {
        line += std::to_string(matrixEntry(v, w)) + " ";
    }
    return line;
}

std::string Graph::edgeListLine(int e) const
{
    std::string line = labels[fromV[e]];
    if (directedFlag[e])
    {
        line += " -> ";
    }
    else
    {
        line += " - ";
    }
    line += labels[toV[e]] + "  w=" + std::to_string(weights[e]);
    return line;
}
