#include "MinHeap.h"

bool MinHeap::less(int i, int j) const
{
    if (keys.get(i) != keys.get(j))
    {
        return keys.get(i) < keys.get(j);
    }
    return values.get(i) < values.get(j);
}

void MinHeap::swapItems(int i, int j)
{
    int k = keys.get(i);
    int v = values.get(i);
    keys.set(i, keys.get(j));
    values.set(i, values.get(j));
    keys.set(j, k);
    values.set(j, v);
}

void MinHeap::siftUp(int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (!less(i, parent))
        {
            break;
        }
        swapItems(i, parent);
        i = parent;
    }
}

void MinHeap::siftDown(int i)
{
    int n = keys.size();
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < n && less(left, smallest))
        {
            smallest = left;
        }
        if (right < n && less(right, smallest))
        {
            smallest = right;
        }
        if (smallest == i)
        {
            break;
        }
        swapItems(i, smallest);
        i = smallest;
    }
}

void MinHeap::push(int key, int value)
{
    keys.add(key);
    values.add(value);
    siftUp(keys.size() - 1);
}

bool MinHeap::popMin(int& key, int& value)
{
    int n = keys.size();
    if (n == 0)
    {
        return false;
    }
    key = keys.get(0);
    value = values.get(0);
    keys.set(0, keys.get(n - 1));
    values.set(0, values.get(n - 1));
    keys.removeLast();
    values.removeLast();
    if (keys.size() > 0)
    {
        siftDown(0);
    }
    return true;
}

bool MinHeap::isEmpty() const
{
    return keys.size() == 0;
}

int MinHeap::size() const
{
    return keys.size();
}

void MinHeap::clear()
{
    keys.clear();
    values.clear();
}
