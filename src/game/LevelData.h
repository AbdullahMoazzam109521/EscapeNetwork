#pragma once
#include <string>
#include "../graph/Graph.h"

// One predefined mission, read from levels/escape_levels.txt.
// This is a plain data record: the loader fills it, the session only reads it.
class LevelData
{
public:
    static const int MAX_ROUNDS = 2;
    static const int MAX_QUESTIONS = 6;
    static const int MAX_EXPECT = 12;

    // which algorithm the mission is about
    static const int K_QUESTIONS = 0;
    static const int K_TRAVERSAL = 1;
    static const int K_DIJKSTRA = 2;
    static const int K_BELLMAN = 3;
    static const int K_KRUSKAL = 4;
    static const int K_PRIM = 5;
    static const int K_TOPO = 6;
    static const int K_BIPARTITE = 7;
    static const int K_CUTS = 8;
    static const int K_FLOW = 9;

    int act;
    int level;
    std::string title;
    std::string topic;
    std::string mission;
    std::string hint;
    std::string explanation;
    int kind;
    int start;
    int target;

    int roundCount;
    Graph graphs[MAX_ROUNDS];

    int questionCount;
    int questionKind[MAX_QUESTIONS];
    int questionA[MAX_QUESTIONS];
    int questionB[MAX_QUESTIONS];

    // Predefined reference outcomes (EXPECT lines of the levels file).
    // Each one is: round number, a name such as "cost" or "flow", and an integer value.
    int expectCount;
    int expectRound[MAX_EXPECT];
    std::string expectName[MAX_EXPECT];
    int expectValue[MAX_EXPECT];

    LevelData();

    bool addExpect(int round, const std::string& name, int value);
    bool hasExpect(int round, const std::string& name) const;
    int expected(int round, const std::string& name) const;

    // a route mission has non-negative travel costs and a reference optimal route
    bool isRoute() const;
    std::string kindName() const;
};
