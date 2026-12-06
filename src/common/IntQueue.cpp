#include "IntQueue.h"

IntQueue::IntQueue()
{
    capacity = 4;
    head = 0;
    count = 0;
    data = new int[capacity];
}

IntQueue::IntQueue(const IntQueue& other)
{
    copyFrom(other);
}

IntQueue::~IntQueue()
{
    delete[] data;
}

IntQueue& IntQueue::operator=(const IntQueue& other)
{
    if (this != &other)
    {
        delete[] data;
        copyFrom(other);
    }
    return *this;
}

void IntQueue::copyFrom(const IntQueue& other)
{
    capacity = other.capacity;
    head = 0;
    count = other.count;
    data = new int[capacity];
    for (int i = 0; i < count; i++)
    {
        data[i] = other.data[(other.head + i) % other.capacity];
    }
}

void IntQueue::grow()
{
    int newCapacity = capacity * 2;
    int* newData = new int[newCapacity];
    for (int i = 0; i < count; i++)
    {
        newData[i] = data[(head + i) % capacity];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
    head = 0;
}

void IntQueue::enqueue(int value)
{
    if (count == capacity)
    {
        grow();
    }
    int tail = (head + count) % capacity;
    data[tail] = value;
    count++;
}

int IntQueue::dequeue()
{
    if (count == 0)
    {
        return 0;
    }
    int value = data[head];
    head = (head + 1) % capacity;
    count--;
    return value;
}

int IntQueue::front() const
{
    if (count == 0)
    {
        return 0;
    }
    return data[head];
}

bool IntQueue::isEmpty() const
{
    return count == 0;
}

int IntQueue::size() const
{
    return count;
}
