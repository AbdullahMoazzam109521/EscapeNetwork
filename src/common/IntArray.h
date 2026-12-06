#pragma once

class IntArray
{
private:
    int* data;
    int count;
    int capacity;

    void grow();
    void copyFrom(const IntArray& other);

public:
    IntArray();
    IntArray(const IntArray& other);
    ~IntArray();
    IntArray& operator=(const IntArray& other);

    void add(int value);
    int get(int index) const;
    void set(int index, int value);
    int size() const;
    void removeLast();
    void clear();
};
