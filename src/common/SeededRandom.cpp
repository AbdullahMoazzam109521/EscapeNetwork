#include "SeededRandom.h"

SeededRandom::SeededRandom(int seed)
{
    state = (unsigned long long)(unsigned int)seed;
}

unsigned long long SeededRandom::step()
{
    state = (state * 1664525ULL + 1013904223ULL) & 0xFFFFFFFFULL;
    return state >> 16;
}

int SeededRandom::nextInt(int maxExclusive)
{
    if (maxExclusive <= 1)
    {
        return 0;
    }
    unsigned long long high = step();
    unsigned long long low = step();
    unsigned long long value = (high << 16) | low;
    return (int)(value % (unsigned long long)maxExclusive);
}

int SeededRandom::nextRange(int lo, int hi)
{
    if (hi <= lo)
    {
        return lo;
    }
    return lo + nextInt(hi - lo + 1);
}
