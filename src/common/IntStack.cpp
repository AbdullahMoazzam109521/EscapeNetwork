#include "IntStack.h"

void IntStack::push(int value)
{
    items.add(value);
}

int IntStack::pop()
{
    if (items.size() == 0)
    {
        return 0;
    }
    int value = items.get(items.size() - 1);
    items.removeLast();
    return value;
}

int IntStack::top() const
{
    if (items.size() == 0)
    {
        return 0;
    }
    return items.get(items.size() - 1);
}

bool IntStack::isEmpty() const
{
    return items.size() == 0;
}

int IntStack::size() const
{
    return items.size();
}
