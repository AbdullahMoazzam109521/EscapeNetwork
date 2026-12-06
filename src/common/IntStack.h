#pragma once
#include "IntArray.h"

class IntStack
{
private:
    IntArray items;

public:
    void push(int value);
    int pop();
    int top() const;
    bool isEmpty() const;
    int size() const;
};
