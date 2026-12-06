#pragma once
#include "../common/IntArray.h"

// Binary min-heap of (key, value) pairs, ordered by key and then by value.
// Used by Dijkstra and Prim. push and popMin are O(log n).
class MinHeap
{
private:
    IntArray keys;
    IntArray values;

    bool less(int i, int j) const;
    void swapItems(int i, int j);
    void siftUp(int i);
    void siftDown(int i);

public:
    void push(int key, int value);
    bool popMin(int& key, int& value);
    bool isEmpty() const;
    int size() const;
    void clear();
};
