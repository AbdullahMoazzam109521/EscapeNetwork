#pragma once

class SeededRandom
{
private:
    unsigned long long state;

    unsigned long long step();

public:
    SeededRandom(int seed);

    int nextInt(int maxExclusive);
    int nextRange(int lo, int hi);
};
