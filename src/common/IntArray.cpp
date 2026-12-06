#include "IntArray.h"

IntArray::IntArray()
{
    capacity = 4;
    count = 0;
    data = new int[capacity];
}

IntArray::IntArray(const IntArray& other)
{
    copyFrom(other);
}

IntArray::~IntArray()
{
    delete[] data;
}

IntArray& IntArray::operator=(const IntArray& other)
{
    if (this != &other)
    {
        delete[] data;
        copyFrom(other);
    }
    return *this;
}

void IntArray::copyFrom(const IntArray& other)
{
    capacity = other.capacity;
    count = other.count;
    data = new int[capacity];
    for (int i = 0; i < count; i++)
    {
        data[i] = other.data[i];
    }
}

void IntArray::grow()
{
    int newCapacity = capacity * 2;
    int* newData = new int[newCapacity];
    for (int i = 0; i < count; i++)
    {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void IntArray::add(int value)
{
    if (count == capacity)
    {
        grow();
    }
    data[count] = value;
    count++;
}

int IntArray::get(int index) const
{
    if (index < 0 || index >= count)
    {
        return 0;
    }
    return data[index];
}

void IntArray::set(int index, int value)
{
    if (index < 0 || index >= count)
    {
        return;
    }
    data[index] = value;
}

int IntArray::size() const
{
    return count;
}

void IntArray::removeLast()
{
    if (count > 0)
    {
        count--;
    }
}

void IntArray::clear()
{
    count = 0;
}
