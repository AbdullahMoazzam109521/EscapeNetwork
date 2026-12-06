#include "UnionFind.h"

UnionFind::UnionFind(int n)
{
    reset(n);
}

void UnionFind::reset(int n)
{
    size_ = n;
    sets = n;
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
        rank_[i] = 0;
    }
}

int UnionFind::find(int v)
{
    int root = v;
    while (parent[root] != root)
    {
        root = parent[root];
    }
    // path compression
    while (parent[v] != root)
    {
        int next = parent[v];
        parent[v] = root;
        v = next;
    }
    return root;
}

bool UnionFind::unite(int a, int b)
{
    int ra = find(a);
    int rb = find(b);
    if (ra == rb)
    {
        return false;
    }
    if (rank_[ra] < rank_[rb])
    {
        parent[ra] = rb;
    }
    else if (rank_[ra] > rank_[rb])
    {
        parent[rb] = ra;
    }
    else
    {
        parent[rb] = ra;
        rank_[ra]++;
    }
    sets--;
    return true;
}

bool UnionFind::sameSet(int a, int b)
{
    return find(a) == find(b);
}

int UnionFind::setCount() const
{
    return sets;
}
