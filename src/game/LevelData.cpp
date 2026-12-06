#include "LevelData.h"

LevelData::LevelData()
{
    act = 0;
    level = 0;
    kind = K_QUESTIONS;
    start = 0;
    target = 0;
    roundCount = 0;
    questionCount = 0;
    expectCount = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++)
    {
        questionKind[i] = 0;
        questionA[i] = 0;
        questionB[i] = 0;
    }
}

bool LevelData::addExpect(int round, const std::string& name, int value)
{
    if (expectCount >= MAX_EXPECT)
    {
        return false;
    }
    expectRound[expectCount] = round;
    expectName[expectCount] = name;
    expectValue[expectCount] = value;
    expectCount++;
    return true;
}

bool LevelData::hasExpect(int round, const std::string& name) const
{
    for (int i = 0; i < expectCount; i++)
    {
        if (expectRound[i] == round && expectName[i] == name)
        {
            return true;
        }
    }
    return false;
}

int LevelData::expected(int round, const std::string& name) const
{
    for (int i = 0; i < expectCount; i++)
    {
        if (expectRound[i] == round && expectName[i] == name)
        {
            return expectValue[i];
        }
    }
    return 0;
}

bool LevelData::isRoute() const
{
    return kind == K_DIJKSTRA;
}

std::string LevelData::kindName() const
{
    if (kind == K_QUESTIONS)
    {
        return "questions";
    }
    if (kind == K_TRAVERSAL)
    {
        return "traversal";
    }
    if (kind == K_DIJKSTRA)
    {
        return "dijkstra";
    }
    if (kind == K_BELLMAN)
    {
        return "bellman";
    }
    if (kind == K_KRUSKAL)
    {
        return "kruskal";
    }
    if (kind == K_PRIM)
    {
        return "prim";
    }
    if (kind == K_TOPO)
    {
        return "topo";
    }
    if (kind == K_BIPARTITE)
    {
        return "bipartite";
    }
    if (kind == K_CUTS)
    {
        return "cuts";
    }
    return "flow";
}
