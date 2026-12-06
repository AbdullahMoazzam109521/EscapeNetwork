#pragma once

class IntQueue
{
private:
    int* data;
    int capacity;
    int head;
    int count;

    void grow();
    void copyFrom(const IntQueue& other);

public:
    IntQueue();
    IntQueue(const IntQueue& other);
    ~IntQueue();
    IntQueue& operator=(const IntQueue& other);

    void enqueue(int value);
    int dequeue();
    int front() const;
    bool isEmpty() const;
    int size() const;
};
