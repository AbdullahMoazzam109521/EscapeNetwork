// Tests for Vault Heist: The Escape Network.
// Section 1 tests every algorithm on its own (no screen, no game). Section 2 tests the
// step-by-step runners the player drives. Section 3 tests the ten missions, heat and stars.
// Run from the project folder. Pass a file name as the first argument to also write a report.
#include <cstdio>
#include <string>
#include "../src/common/IntArray.h"
#include "../src/common/IntQueue.h"
#include "../src/common/IntStack.h"
#include "../src/common/SeededRandom.h"
#include "../src/graph/Graph.h"
#include "../src/graph/GraphAlgorithms.h"
#include "../src/graph/MinHeap.h"
#include "../src/graph/UnionFind.h"
#include "../src/graph/Validator.h"
#include "../src/graph/AlgoRunner.h"
#include "../src/graph/TraversalRunners.h"
#include "../src/graph/PathRunners.h"
#include "../src/graph/TreeRunners.h"
#include "../src/graph/OrderRunners.h"
#include "../src/graph/FlowRunners.h"
#include "../src/graph/QuestionRunner.h"
#include "../src/game/ScoreManager.h"
#include "../src/game/LevelManager.h"
#include "../src/game/MissionSession.h"
#include "../src/game/SaveManager.h"

// Counts the results. It is passed to every test function (no global variables).
class Tester
{
public:
    int passed;
    int failed;
    FILE* reportFile;

    Tester()
    {
        passed = 0;
        failed = 0;
        reportFile = 0;
    }

    void check(bool condition, const char* name)
    {
        if (condition)
        {
            passed++;
        }
        else
        {
            failed++;
        }
        const char* word = condition ? "PASS" : "FAIL";
        printf("%s: %s\n", word, name);
        if (reportFile != 0)
        {
            fprintf(reportFile, "%s: %s\n", word, name);
        }
    }

    void section(const char* title)
    {
        printf("\n--- %s ---\n", title);
        if (reportFile != 0)
        {
            fprintf(reportFile, "\n--- %s ---\n", title);
        }
    }

    void note(const char* text)
    {
        printf("    %s\n", text);
        if (reportFile != 0)
        {
            fprintf(reportFile, "    %s\n", text);
        }
    }
};

// ---------------------------------------------------------------- small helpers

static void makeVertices(Graph& g, int n)
{
    g.clear();
    for (int i = 0; i < n; i++)
    {
        std::string label(1, (char)('A' + i));
        g.addVertex(label, 100 + 60 * i, 200);
    }
}

static void undirected(Graph& g, int a, int b, int w)
{
    g.addEdge(a, b, w, 0, false);
}

static void directedEdge(Graph& g, int a, int b, int w)
{
    g.addEdge(a, b, w, 0, true);
}

static void pipe(Graph& g, int a, int b, int capacity)
{
    g.addEdge(a, b, 1, capacity, true);
}

static std::string listText(const IntArray& a)
{
    std::string s;
    for (int i = 0; i < a.size(); i++)
    {
        if (i > 0)
        {
            s += " ";
        }
        s += std::to_string(a.get(i));
    }
    return s;
}

static bool sameList(const IntArray& a, const char* expected)
{
    return listText(a) == std::string(expected);
}

// a random graph for the cross-check tests
static void randomGraph(Graph& g, SeededRandom& rnd, int n, int edges, bool directed, int minW, int maxW)
{
    makeVertices(g, n);
    int tries = 0;
    int made = 0;
    while (made < edges && tries < 200)
    {
        tries++;
        int a = rnd.nextInt(n);
        int b = rnd.nextInt(n);
        if (a == b)
        {
            continue;
        }
        bool exists = false;
        for (int e = 0; e < g.edgeCount(); e++)
        {
            bool same = (g.edgeFrom(e) == a && g.edgeTo(e) == b);
            bool flipped = (g.edgeFrom(e) == b && g.edgeTo(e) == a);
            if (same || flipped)
            {
                exists = true;
            }
        }
        if (exists)
        {
            continue;
        }
        int w = rnd.nextRange(minW, maxW);
        g.addEdge(a, b, w, rnd.nextRange(1, 9), directed);
        made++;
    }
    g.finish();
}

// ================================================================ 1. algorithms

static void testContainers(Tester& T)
{
    T.section("Containers: IntArray, IntQueue, IntStack, MinHeap, UnionFind");
    IntArray a;
    for (int i = 0; i < 100; i++)
    {
        a.add(i * 3);
    }
    T.check(a.size() == 100 && a.get(99) == 297, "IntArray grows past its start capacity");
    IntArray copy = a;
    copy.set(0, 77);
    T.check(a.get(0) == 0 && copy.get(0) == 77, "IntArray copy is independent");

    MinHeap heap;
    int keys[8] = { 5, 3, 9, 1, 7, 3, 8, 2 };
    for (int i = 0; i < 8; i++)
    {
        heap.push(keys[i], i);
    }
    bool sorted = true;
    int previous = -1;
    int key = 0;
    int value = 0;
    int popped = 0;
    while (heap.popMin(key, value))
    {
        if (key < previous)
        {
            sorted = false;
        }
        previous = key;
        popped++;
    }
    T.check(sorted && popped == 8, "MinHeap pops keys in nondecreasing order");
    T.check(!heap.popMin(key, value), "MinHeap pop on empty heap is refused");

    UnionFind sets(6);
    T.check(sets.setCount() == 6, "UnionFind starts with one set per vertex");
    T.check(sets.unite(0, 1) && sets.unite(1, 2), "UnionFind joins different sets");
    T.check(!sets.unite(0, 2), "UnionFind refuses to join a set with itself");
    T.check(sets.sameSet(0, 2) && !sets.sameSet(0, 5), "UnionFind sameSet");
    T.check(sets.setCount() == 4, "UnionFind counts sets");
}

static void testRepresentations(Tester& T)
{
    T.section("Graph model: adjacency list, matrix, edge list");
    Graph g;
    makeVertices(g, 4);
    directedEdge(g, 0, 1, 3);
    directedEdge(g, 0, 2, 4);
    undirected(g, 2, 3, 5);
    g.finish();
    T.check(g.vertexCount() == 4 && g.edgeCount() == 3, "counts");
    T.check(g.outDegree(0) == 2 && g.inDegree(1) == 1, "out-degree and in-degree of a directed graph");
    T.check(g.matrixEntry(0, 1) == 1 && g.matrixEntry(1, 0) == 0, "matrix is not symmetric for a directed street");
    T.check(g.matrixEntry(2, 3) == 1 && g.matrixEntry(3, 2) == 1, "matrix is symmetric for an undirected street");
    T.check(g.adjCount(3) == 1 && g.adjCount(1) == 0, "an undirected street is listed at both ends, a directed one at its tail");
    T.check(g.edgeBetween(1, 0) < 0 && g.edgeBetween(0, 1) == 0, "edgeBetween respects direction");
    Graph copy = g;
    copy.addEdge(1, 3, 1, 0, false);
    T.check(g.edgeCount() == 3 && copy.edgeCount() == 4, "a copied graph is independent");
    T.check(g.addEdge(0, 0, 1, 0, false) < 0, "a self loop is refused");
    T.check(g.addEdge(0, 9, 1, 0, false) < 0, "an edge to a missing vertex is refused");
}

static void testTraversal(Tester& T)
{
    T.section("BFS and DFS");
    Graph g;
    makeVertices(g, 6);
    undirected(g, 0, 1, 1);
    undirected(g, 0, 2, 1);
    undirected(g, 1, 3, 1);
    undirected(g, 2, 3, 1);
    undirected(g, 3, 4, 1);
    undirected(g, 4, 5, 1);
    g.finish();
    IntArray order;
    int layer[Graph::MAX_V];
    int parent[Graph::MAX_V];
    GraphAlgorithms::bfs(g, 0, order, layer, parent);
    std::string why;
    T.check(sameList(order, "0 1 2 3 4 5"), "BFS order on a connected graph");
    T.check(layer[0] == 0 && layer[3] == 2 && layer[5] == 4, "BFS layers count streets from the start");
    T.check(Validator::checkTraversal(g, 0, order, parent, why), "BFS: each vertex once, parent links are real streets");
    T.check(Validator::checkBfsLayers(g, 0, order, layer, why), "BFS layers are shortest street counts");
    GraphAlgorithms::dfs(g, 0, order, parent);
    T.check(sameList(order, "0 1 3 2 4 5"), "DFS order on a connected graph");
    T.check(Validator::checkTraversal(g, 0, order, parent, why), "DFS: each vertex once, parent links are real streets");
    T.check(Validator::checkDfsTree(g, 0, order, parent, why), "DFS tree has no cross streets");

    Graph split;
    makeVertices(split, 6);
    undirected(split, 0, 1, 1);
    undirected(split, 1, 2, 1);
    undirected(split, 3, 4, 1);
    split.finish();
    GraphAlgorithms::bfs(split, 0, order, layer, parent);
    T.check(sameList(order, "0 1 2") && layer[3] == -1, "BFS on a disconnected graph reaches only its own component");
    T.check(Validator::checkTraversal(split, 0, order, parent, why), "disconnected BFS is a valid traversal");
    GraphAlgorithms::dfs(split, 3, order, parent);
    T.check(sameList(order, "3 4"), "DFS on a disconnected graph reaches only its own component");

    Graph one;
    makeVertices(one, 1);
    one.finish();
    GraphAlgorithms::bfs(one, 0, order, layer, parent);
    T.check(sameList(order, "0") && layer[0] == 0, "BFS on a single vertex");
    GraphAlgorithms::dfs(one, 0, order, parent);
    T.check(sameList(order, "0"), "DFS on a single vertex");

    Graph directed;
    makeVertices(directed, 3);
    directedEdge(directed, 0, 1, 1);
    directedEdge(directed, 2, 1, 1);
    directed.finish();
    GraphAlgorithms::bfs(directed, 0, order, layer, parent);
    T.check(sameList(order, "0 1"), "BFS follows the direction of one-way streets");
}

static void testComponentsAndCycles(Tester& T)
{
    T.section("Connected components and cycle detection");
    Graph g;
    makeVertices(g, 7);
    undirected(g, 0, 1, 1);
    undirected(g, 1, 2, 1);
    undirected(g, 3, 4, 1);
    undirected(g, 5, 6, 1);
    g.finish();
    int component[Graph::MAX_V];
    T.check(GraphAlgorithms::components(g, component) == 3, "three components");
    T.check(component[0] == component[2] && component[0] != component[3] && component[5] == component[6], "component labels group the right vertices");
    T.check(!GraphAlgorithms::hasCycleUndirected(g), "a forest has no cycle");

    Graph tree;
    makeVertices(tree, 5);
    undirected(tree, 0, 1, 1);
    undirected(tree, 0, 2, 1);
    undirected(tree, 2, 3, 1);
    undirected(tree, 2, 4, 1);
    tree.finish();
    T.check(GraphAlgorithms::components(tree, component) == 1, "a tree is one component");
    T.check(!GraphAlgorithms::hasCycleUndirected(tree), "a tree has no cycle");

    Graph loop;
    makeVertices(loop, 5);
    undirected(loop, 0, 1, 1);
    undirected(loop, 1, 2, 1);
    undirected(loop, 2, 0, 1);
    undirected(loop, 2, 3, 1);
    loop.finish();
    T.check(GraphAlgorithms::hasCycleUndirected(loop), "a triangle is a cycle");
    T.check(GraphAlgorithms::components(loop, component) == 2, "the isolated vertex is its own component");

    Graph single;
    makeVertices(single, 1);
    single.finish();
    T.check(GraphAlgorithms::components(single, component) == 1 && !GraphAlgorithms::hasCycleUndirected(single), "a single vertex");
}

static void testDijkstra(Tester& T)
{
    T.section("Dijkstra");
    Graph g;
    makeVertices(g, 7);
    undirected(g, 0, 1, 4);
    undirected(g, 0, 2, 1);
    undirected(g, 2, 1, 2);
    undirected(g, 1, 3, 1);
    undirected(g, 2, 3, 5);
    undirected(g, 3, 4, 3);
    undirected(g, 4, 5, 0);
    g.finish();
    int dist[Graph::MAX_V];
    int parent[Graph::MAX_V];
    std::string why;
    T.check(GraphAlgorithms::dijkstra(g, 0, dist, parent), "Dijkstra accepts non-negative weights");
    T.check(dist[1] == 3 && dist[2] == 1 && dist[3] == 4 && dist[4] == 7, "shortest distances with several candidate paths");
    T.check(dist[5] == 7, "a zero-weight edge adds nothing");
    T.check(dist[6] >= Graph::INF, "an unreachable vertex stays at infinity");
    T.check(Validator::checkShortestPaths(g, 0, dist, parent, why), "reconstructed routes are valid and match the distances");
    int floyd[Graph::MAX_V];
    Validator::floydDistances(g, 0, floyd);
    bool same = true;
    for (int v = 0; v < 7; v++)
    {
        if (floyd[v] != dist[v])
        {
            same = false;
        }
    }
    T.check(same, "Dijkstra equals the Floyd-Warshall oracle");

    Graph negative;
    makeVertices(negative, 3);
    directedEdge(negative, 0, 1, 4);
    directedEdge(negative, 1, 2, -2);
    negative.finish();
    T.check(!GraphAlgorithms::dijkstra(negative, 0, dist, parent), "Dijkstra rejects a negative weight");
}

static void testBellmanFord(Tester& T)
{
    T.section("Bellman-Ford");
    int dist[Graph::MAX_V];
    int parent[Graph::MAX_V];
    std::string why;

    Graph g;
    makeVertices(g, 4);
    directedEdge(g, 0, 1, 4);
    directedEdge(g, 0, 2, 5);
    directedEdge(g, 1, 2, -3);
    directedEdge(g, 2, 3, 2);
    g.finish();
    int result = GraphAlgorithms::bellmanFord(g, 0, dist, parent);
    T.check(result == GraphAlgorithms::BF_OK, "negative edge, no negative cycle: OK");
    T.check(dist[2] == 1 && dist[3] == 3, "the negative edge gives a shorter route");
    T.check(Validator::checkBellmanFord(g, 0, dist, false, why), "distances pass the independent check");

    Graph cycle;
    makeVertices(cycle, 4);
    directedEdge(cycle, 0, 1, 1);
    directedEdge(cycle, 1, 2, -3);
    directedEdge(cycle, 2, 1, 1);
    directedEdge(cycle, 2, 3, 1);
    cycle.finish();
    result = GraphAlgorithms::bellmanFord(cycle, 0, dist, parent);
    T.check(result == GraphAlgorithms::BF_NEGATIVE_CYCLE, "a negative cycle reachable from the source is detected");
    T.check(Validator::checkBellmanFord(cycle, 0, dist, true, why), "the cycle report agrees with the oracle");

    Graph hidden;
    makeVertices(hidden, 4);
    directedEdge(hidden, 0, 1, 2);
    directedEdge(hidden, 2, 3, -1);
    directedEdge(hidden, 3, 2, -1);
    hidden.finish();
    result = GraphAlgorithms::bellmanFord(hidden, 0, dist, parent);
    T.check(result == GraphAlgorithms::BF_OK, "a negative cycle that is NOT reachable is ignored");
    T.check(dist[1] == 2 && dist[2] >= Graph::INF, "unreachable vertices stay at infinity");
    T.check(Validator::checkBellmanFord(hidden, 0, dist, false, why), "unreachable-cycle graph passes the check");
}

static void testSpanningTrees(Tester& T)
{
    T.section("Kruskal + Union-Find and Prim");
    Graph g;
    makeVertices(g, 5);
    undirected(g, 0, 1, 2);
    undirected(g, 0, 3, 6);
    undirected(g, 1, 2, 3);
    undirected(g, 1, 3, 8);
    undirected(g, 1, 4, 5);
    undirected(g, 2, 4, 7);
    undirected(g, 3, 4, 9);
    g.finish();
    IntArray kruskalEdges;
    IntArray primEdges;
    bool spanning = false;
    int kw = GraphAlgorithms::kruskal(g, kruskalEdges, spanning);
    int pw = GraphAlgorithms::prim(g, 0, primEdges);
    std::string why;
    T.check(spanning && kruskalEdges.size() == 4, "Kruskal uses V-1 edges");
    T.check(kw == 16 && pw == 16, "Kruskal and Prim both give weight 16");
    T.check(Validator::checkSpanningTree(g, kruskalEdges, why), "Kruskal result is connected and acyclic");
    T.check(Validator::checkSpanningTree(g, primEdges, why), "Prim result is connected and acyclic");
    T.check(Validator::bruteForceMstWeight(g) == 16, "brute force over all edge subsets agrees");

    Graph equal;
    makeVertices(equal, 4);
    undirected(equal, 0, 1, 1);
    undirected(equal, 1, 2, 1);
    undirected(equal, 2, 3, 1);
    undirected(equal, 3, 0, 1);
    undirected(equal, 0, 2, 1);
    equal.finish();
    kw = GraphAlgorithms::kruskal(equal, kruskalEdges, spanning);
    pw = GraphAlgorithms::prim(equal, 0, primEdges);
    T.check(kw == 3 && pw == 3, "equal weights: any tree has weight V-1");
    T.check(Validator::checkSpanningTree(equal, kruskalEdges, why) && Validator::checkSpanningTree(equal, primEdges, why), "equal-weight results are valid trees");

    Graph split;
    makeVertices(split, 5);
    undirected(split, 0, 1, 2);
    undirected(split, 1, 2, 3);
    undirected(split, 3, 4, 1);
    split.finish();
    kw = GraphAlgorithms::kruskal(split, kruskalEdges, spanning);
    T.check(!spanning && kruskalEdges.size() == 3 && kw == 6, "a disconnected graph gives a minimum spanning forest");
    pw = GraphAlgorithms::prim(split, 0, primEdges);
    T.check(primEdges.size() == 2 && pw == 5, "Prim grows only the start component");
}

static void testOrderAndColour(Tester& T)
{
    T.section("Topological sort and bipartite check");
    Graph dag;
    makeVertices(dag, 4);
    directedEdge(dag, 0, 1, 1);
    directedEdge(dag, 0, 2, 1);
    directedEdge(dag, 1, 3, 1);
    directedEdge(dag, 2, 3, 1);
    dag.finish();
    IntArray order;
    std::string why;
    T.check(GraphAlgorithms::topologicalSort(dag, order), "a DAG has an order");
    T.check(order.size() == 4 && Validator::checkTopologicalOrder(dag, order, why), "for every edge u -> v, u comes before v");
    IntArray other;
    other.add(0);
    other.add(2);
    other.add(1);
    other.add(3);
    T.check(Validator::checkTopologicalOrder(dag, other, why), "a second valid order is accepted (several exist)");
    IntArray bad;
    bad.add(1);
    bad.add(0);
    bad.add(2);
    bad.add(3);
    T.check(!Validator::checkTopologicalOrder(dag, bad, why), "an order that breaks an edge is rejected");

    Graph cyclic;
    makeVertices(cyclic, 4);
    directedEdge(cyclic, 0, 1, 1);
    directedEdge(cyclic, 1, 2, 1);
    directedEdge(cyclic, 2, 1, 1);
    directedEdge(cyclic, 2, 3, 1);
    cyclic.finish();
    T.check(!GraphAlgorithms::topologicalSort(cyclic, order), "a directed cycle has no order");
    T.check(order.size() < 4 && Validator::hasDirectedCycle(cyclic), "Kahn outputs fewer than V vertices on a cycle");

    int color[Graph::MAX_V];
    int conflict = -1;
    Graph tree;
    makeVertices(tree, 5);
    undirected(tree, 0, 1, 1);
    undirected(tree, 0, 2, 1);
    undirected(tree, 1, 3, 1);
    undirected(tree, 1, 4, 1);
    tree.finish();
    T.check(GraphAlgorithms::bipartite(tree, color, conflict), "a tree is bipartite");
    T.check(Validator::checkBipartite(tree, color, why), "no street joins two vertices of the same colour");

    Graph even;
    makeVertices(even, 4);
    undirected(even, 0, 1, 1);
    undirected(even, 1, 2, 1);
    undirected(even, 2, 3, 1);
    undirected(even, 3, 0, 1);
    even.finish();
    T.check(GraphAlgorithms::bipartite(even, color, conflict), "an even cycle is bipartite");

    Graph odd;
    makeVertices(odd, 3);
    undirected(odd, 0, 1, 1);
    undirected(odd, 1, 2, 1);
    undirected(odd, 2, 0, 1);
    odd.finish();
    T.check(!GraphAlgorithms::bipartite(odd, color, conflict) && conflict >= 0, "an odd cycle is not bipartite and a conflict street is reported");
    T.check(!Validator::isBipartiteOracle(odd) && Validator::isBipartiteOracle(even), "the brute-force oracle agrees");
}

static void testCuts(Tester& T)
{
    T.section("Bridges and articulation points");
    bool cut[Graph::MAX_V];
    bool bridge[Graph::MAX_E];
    std::string why;

    Graph path;
    makeVertices(path, 4);
    undirected(path, 0, 1, 1);
    undirected(path, 1, 2, 1);
    undirected(path, 2, 3, 1);
    path.finish();
    GraphAlgorithms::cuts(path, cut, bridge);
    T.check(!cut[0] && cut[1] && cut[2] && !cut[3], "path graph: the two middle vertices are articulation points");
    T.check(bridge[0] && bridge[1] && bridge[2], "path graph: every street is a bridge");
    T.check(Validator::checkCuts(path, cut, bridge, why), "remove-and-recount confirms the path graph");

    Graph ring;
    makeVertices(ring, 5);
    for (int i = 0; i < 5; i++)
    {
        undirected(ring, i, (i + 1) % 5, 1);
    }
    ring.finish();
    GraphAlgorithms::cuts(ring, cut, bridge);
    bool none = true;
    for (int v = 0; v < 5; v++)
    {
        if (cut[v])
        {
            none = false;
        }
    }
    for (int e = 0; e < 5; e++)
    {
        if (bridge[e])
        {
            none = false;
        }
    }
    T.check(none, "a simple cycle has no articulation point and no bridge");
    T.check(Validator::checkCuts(ring, cut, bridge, why), "remove-and-recount confirms the cycle");

    Graph tail;
    makeVertices(tail, 4);
    undirected(tail, 0, 1, 1);
    undirected(tail, 1, 2, 1);
    undirected(tail, 2, 0, 1);
    undirected(tail, 2, 3, 1);
    tail.finish();
    GraphAlgorithms::cuts(tail, cut, bridge);
    T.check(cut[2] && !cut[0] && !cut[1] && !cut[3], "triangle with a tail: only the junction is an articulation point");
    T.check(bridge[3] && !bridge[0] && !bridge[1] && !bridge[2], "triangle with a tail: only the tail street is a bridge");
    T.check(Validator::checkCuts(tail, cut, bridge, why), "remove-and-recount confirms the tail graph");
    bool wrong[Graph::MAX_V];
    for (int v = 0; v < 4; v++)
    {
        wrong[v] = cut[v];
    }
    wrong[0] = true;
    T.check(!Validator::checkCuts(tail, wrong, bridge, why), "a wrong candidate is rejected");

    Graph star;
    makeVertices(star, 4);
    undirected(star, 0, 1, 1);
    undirected(star, 0, 2, 1);
    undirected(star, 0, 3, 1);
    star.finish();
    GraphAlgorithms::cuts(star, cut, bridge);
    T.check(cut[0] && !cut[1], "the root of a DFS tree with several children is a cut vertex");
}

static void testFlow(Tester& T)
{
    T.section("Maximum flow (Edmonds-Karp)");
    Graph g;
    makeVertices(g, 6);
    pipe(g, 0, 1, 16);
    pipe(g, 0, 2, 13);
    pipe(g, 1, 3, 12);
    pipe(g, 2, 1, 4);
    pipe(g, 2, 4, 14);
    pipe(g, 3, 2, 9);
    pipe(g, 3, 5, 20);
    pipe(g, 4, 3, 7);
    pipe(g, 4, 5, 4);
    g.finish();
    int flow[Graph::MAX_E];
    bool side[Graph::MAX_V];
    std::string why;
    int value = GraphAlgorithms::maxFlow(g, 0, 5, flow, side);
    T.check(value == 23, "network with several augmenting paths: max flow 23");
    T.check(Validator::checkFlow(g, 0, 5, flow, value, side, why), "capacity limits and flow conservation hold, flow equals a cut");
    T.check(Validator::bruteForceMinCut(g, 0, 5) == 23, "brute force over all cuts: min cut 23 = max flow");

    Graph line;
    makeVertices(line, 3);
    pipe(line, 0, 1, 5);
    pipe(line, 1, 2, 3);
    line.finish();
    value = GraphAlgorithms::maxFlow(line, 0, 2, flow, side);
    T.check(value == 3, "the narrowest street limits the flow");

    Graph none;
    makeVertices(none, 3);
    pipe(none, 0, 1, 5);
    none.finish();
    value = GraphAlgorithms::maxFlow(none, 0, 2, flow, side);
    T.check(value == 0 && Validator::checkFlow(none, 0, 2, flow, value, side, why), "no path to the sink: flow 0");

    // a case that needs a reverse residual edge
    Graph reverse;
    makeVertices(reverse, 4);
    pipe(reverse, 0, 1, 1);
    pipe(reverse, 0, 2, 1);
    pipe(reverse, 1, 2, 1);
    pipe(reverse, 1, 3, 1);
    pipe(reverse, 2, 3, 1);
    reverse.finish();
    value = GraphAlgorithms::maxFlow(reverse, 0, 3, flow, side);
    T.check(value == 2 && Validator::checkFlow(reverse, 0, 3, flow, value, side, why), "diamond with a cross street: max flow 2");
}

static void testRandomised(Tester& T)
{
    T.section("Randomised cross-checks (200 small graphs per algorithm)");
    SeededRandom rnd(2024);
    int bad = 0;
    std::string why;
    for (int round = 0; round < 200; round++)
    {
        Graph g;
        int n = rnd.nextRange(2, 8);
        randomGraph(g, rnd, n, rnd.nextRange(1, 14), false, 0, 9);
        int dist[Graph::MAX_V];
        int parent[Graph::MAX_V];
        int floyd[Graph::MAX_V];
        GraphAlgorithms::dijkstra(g, 0, dist, parent);
        Validator::floydDistances(g, 0, floyd);
        for (int v = 0; v < n; v++)
        {
            if (dist[v] != floyd[v])
            {
                bad++;
            }
        }
        if (!Validator::checkShortestPaths(g, 0, dist, parent, why))
        {
            bad++;
        }
    }
    T.check(bad == 0, "Dijkstra equals Floyd-Warshall on 200 random graphs");

    bad = 0;
    for (int round = 0; round < 200; round++)
    {
        Graph g;
        int n = rnd.nextRange(2, 7);
        randomGraph(g, rnd, n, rnd.nextRange(1, 12), true, -3, 8);
        int dist[Graph::MAX_V];
        int parent[Graph::MAX_V];
        int floyd[Graph::MAX_V];
        bool cycle = Validator::floydDistances(g, 0, floyd);
        int result = GraphAlgorithms::bellmanFord(g, 0, dist, parent);
        if (cycle != (result == GraphAlgorithms::BF_NEGATIVE_CYCLE))
        {
            bad++;
            continue;
        }
        if (!cycle)
        {
            for (int v = 0; v < n; v++)
            {
                if (dist[v] != floyd[v])
                {
                    bad++;
                }
            }
        }
        if (!Validator::checkBellmanFord(g, 0, dist, cycle, why))
        {
            bad++;
        }
    }
    T.check(bad == 0, "Bellman-Ford (negative edges) equals the oracle, cycles agree, on 200 graphs");

    bad = 0;
    for (int round = 0; round < 200; round++)
    {
        Graph g;
        int n = rnd.nextRange(3, 7);
        randomGraph(g, rnd, n, rnd.nextRange(n - 1, 12), false, 1, 9);
        IntArray kruskalEdges;
        IntArray primEdges;
        bool spanning = false;
        int kw = GraphAlgorithms::kruskal(g, kruskalEdges, spanning);
        int pw = GraphAlgorithms::prim(g, 0, primEdges);
        int brute = Validator::bruteForceMstWeight(g);
        int component[Graph::MAX_V];
        int pieces = GraphAlgorithms::components(g, component);
        if (kw != brute)
        {
            bad++;
        }
        if (pieces == 1 && pw != kw)
        {
            bad++;
        }
        if (pieces == 1 && !Validator::checkSpanningTree(g, kruskalEdges, why))
        {
            bad++;
        }
        if (pieces == 1 && !Validator::checkSpanningTree(g, primEdges, why))
        {
            bad++;
        }
    }
    T.check(bad == 0, "Kruskal = Prim = brute force on 200 graphs; trees are valid");

    bad = 0;
    for (int round = 0; round < 200; round++)
    {
        Graph g;
        int n = rnd.nextRange(2, 8);
        randomGraph(g, rnd, n, rnd.nextRange(1, 14), false, 1, 5);
        int color[Graph::MAX_V];
        int conflict = -1;
        bool result = GraphAlgorithms::bipartite(g, color, conflict);
        if (result != Validator::isBipartiteOracle(g))
        {
            bad++;
        }
        if (result && !Validator::checkBipartite(g, color, why))
        {
            bad++;
        }
        bool cut[Graph::MAX_V];
        bool bridge[Graph::MAX_E];
        GraphAlgorithms::cuts(g, cut, bridge);
        if (!Validator::checkCuts(g, cut, bridge, why))
        {
            bad++;
        }
    }
    T.check(bad == 0, "bipartite and bridges/articulation points agree with the oracles on 200 graphs");

    bad = 0;
    for (int round = 0; round < 200; round++)
    {
        Graph g;
        int n = rnd.nextRange(2, 7);
        randomGraph(g, rnd, n, rnd.nextRange(1, 12), true, 1, 5);
        IntArray order;
        bool ok = GraphAlgorithms::topologicalSort(g, order);
        if (ok == Validator::hasDirectedCycle(g))
        {
            bad++;
        }
        if (ok && !Validator::checkTopologicalOrder(g, order, why))
        {
            bad++;
        }
        int flow[Graph::MAX_E];
        bool side[Graph::MAX_V];
        int value = GraphAlgorithms::maxFlow(g, 0, n - 1, flow, side);
        if (!Validator::checkFlow(g, 0, n - 1, flow, value, side, why))
        {
            bad++;
        }
        if (value != Validator::bruteForceMinCut(g, 0, n - 1))
        {
            bad++;
        }
    }
    T.check(bad == 0, "Kahn and Edmonds-Karp agree with the oracles (max flow = brute-force min cut) on 200 graphs");
}

// ================================================================ 2. runners

static void testRunners(Tester& T)
{
    T.section("Step-by-step runners: the player decides, the runner checks");
    std::string why;

    Graph g;
    makeVertices(g, 6);
    undirected(g, 0, 1, 1);
    undirected(g, 0, 2, 1);
    undirected(g, 1, 3, 1);
    undirected(g, 2, 3, 1);
    undirected(g, 3, 4, 1);
    undirected(g, 4, 5, 1);
    g.finish();

    BfsRunner bfs(&g, 0);
    T.check(!bfs.play(AlgoRunner::MOVE_VERTEX, 3), "BFS: choosing a vertex that is not at the front is refused");
    T.check(bfs.moves() == 0 && !bfs.isFinished(), "a refused move changes nothing");
    T.check(bfs.play(AlgoRunner::MOVE_VERTEX, 0), "BFS: the front of the queue is accepted");
    T.check(bfs.runToEnd(100) && bfs.verify(why), "BFS: Run finishes and the result passes validation");
    IntArray expected;
    int layer[Graph::MAX_V];
    int parent[Graph::MAX_V];
    GraphAlgorithms::bfs(g, 0, expected, layer, parent);
    T.check(listText(bfs.visitOrder()) == listText(expected), "BFS runner and textbook BFS give the same order");
    bfs.restart();
    T.check(bfs.moves() == 0 && !bfs.isFinished() && bfs.visitOrder().size() == 0, "Restart restores the initial state");

    DfsRunner dfs(&g, 0, false);
    T.check(dfs.runToEnd(200) && dfs.verify(why), "DFS: Run finishes and passes validation");
    T.check(dfs.visitOrder().size() == 6, "DFS visits every reachable vertex");

    Graph weighted;
    makeVertices(weighted, 5);
    undirected(weighted, 0, 1, 4);
    undirected(weighted, 0, 2, 1);
    undirected(weighted, 2, 1, 2);
    undirected(weighted, 1, 3, 1);
    undirected(weighted, 2, 3, 5);
    undirected(weighted, 3, 4, 3);
    weighted.finish();
    DijkstraRunner dj(&weighted, 0);
    T.check(!dj.play(AlgoRunner::MOVE_VERTEX, 1), "Dijkstra: a vertex that is not the smallest tentative distance is refused");
    T.check(dj.runToEnd(100) && dj.verify(why), "Dijkstra: Run finishes and passes validation");
    int dist[Graph::MAX_V];
    GraphAlgorithms::dijkstra(weighted, 0, dist, parent);
    T.check(dj.distance(3) == dist[3] && dj.distance(4) == dist[4], "Dijkstra runner and textbook Dijkstra give the same distances");
    IntArray route;
    dj.pathTo(4, route);
    T.check(listText(route) == "0 2 1 3 4", "the shortest path is reconstructed from parent links");

    Graph neg;
    makeVertices(neg, 4);
    directedEdge(neg, 0, 1, 4);
    directedEdge(neg, 0, 2, 5);
    directedEdge(neg, 1, 2, -3);
    directedEdge(neg, 2, 3, 2);
    neg.finish();
    BellmanFordRunner bf(&neg, 0);
    T.check(bf.runToEnd(200) && bf.verify(why) && !bf.foundNegativeCycle(), "Bellman-Ford runner: negative edge, no cycle");
    T.check(bf.distance(3) == 3, "negative weights are kept: distance 3");

    Graph cyc;
    makeVertices(cyc, 3);
    directedEdge(cyc, 0, 1, 1);
    directedEdge(cyc, 1, 2, -3);
    directedEdge(cyc, 2, 1, 1);
    cyc.finish();
    BellmanFordRunner bc(&cyc, 0);
    T.check(bc.runToEnd(300) && bc.foundNegativeCycle() && bc.verify(why), "Bellman-Ford runner: reachable negative cycle detected in pass V");

    Graph mst;
    makeVertices(mst, 5);
    undirected(mst, 0, 1, 2);
    undirected(mst, 0, 3, 6);
    undirected(mst, 1, 2, 3);
    undirected(mst, 1, 3, 8);
    undirected(mst, 1, 4, 5);
    undirected(mst, 2, 4, 7);
    undirected(mst, 3, 4, 9);
    mst.finish();
    KruskalRunner kr(&mst);
    int first = kr.currentEdge();
    T.check(!kr.play(AlgoRunner::MOVE_REJECT, first), "Kruskal: rejecting an edge that joins two groups is refused");
    T.check(kr.play(AlgoRunner::MOVE_ACCEPT, first), "Kruskal: accepting the cheapest edge");
    T.check(kr.runToEnd(100) && kr.verify(why) && kr.totalWeight() == 16, "Kruskal runner: weight 16 and a valid tree");
    PrimRunner pr(&mst, 0);
    T.check(!pr.play(AlgoRunner::MOVE_EDGE, 1), "Prim: an edge that is not the cheapest crossing edge is refused");
    T.check(pr.runToEnd(100) && pr.verify(why) && pr.totalWeight() == 16, "Prim runner: weight 16 and a valid tree");

    Graph dag;
    makeVertices(dag, 4);
    directedEdge(dag, 0, 1, 1);
    directedEdge(dag, 0, 2, 1);
    directedEdge(dag, 1, 3, 1);
    directedEdge(dag, 2, 3, 1);
    dag.finish();
    TopoRunner tp(&dag);
    T.check(!tp.play(AlgoRunner::MOVE_VERTEX, 3), "Kahn: a vertex with in-degree > 0 is refused");
    T.check(!tp.play(AlgoRunner::MOVE_ANSWER, 1), "Kahn: 'No valid order' on a DAG is refused");
    T.check(tp.runToEnd(100) && tp.verify(why) && !tp.declaredCycle(), "Kahn runner: a DAG gets a valid order");
    Graph loop;
    makeVertices(loop, 3);
    directedEdge(loop, 0, 1, 1);
    directedEdge(loop, 1, 2, 1);
    directedEdge(loop, 2, 1, 1);
    loop.finish();
    TopoRunner tl(&loop);
    T.check(tl.runToEnd(100) && tl.declaredCycle() && tl.verify(why), "Kahn runner: a directed cycle is reported");

    Graph even;
    makeVertices(even, 4);
    undirected(even, 0, 1, 1);
    undirected(even, 1, 2, 1);
    undirected(even, 2, 3, 1);
    undirected(even, 3, 0, 1);
    even.finish();
    BipartiteRunner be(&even);
    T.check(be.runToEnd(100) && !be.foundConflict() && be.verify(why), "Bipartite runner: even cycle gets two groups");
    T.check(be.groupOf(0) != be.groupOf(1) && be.groupOf(0) == be.groupOf(2), "neighbours are in different groups");
    Graph odd;
    makeVertices(odd, 3);
    undirected(odd, 0, 1, 1);
    undirected(odd, 1, 2, 1);
    undirected(odd, 2, 0, 1);
    odd.finish();
    BipartiteRunner bo(&odd);
    T.check(bo.runToEnd(100) && bo.foundConflict() && bo.verify(why), "Bipartite runner: odd cycle gives a conflict street");

    Graph net;
    makeVertices(net, 6);
    pipe(net, 0, 1, 16);
    pipe(net, 0, 2, 13);
    pipe(net, 1, 3, 12);
    pipe(net, 2, 1, 4);
    pipe(net, 2, 4, 14);
    pipe(net, 3, 2, 9);
    pipe(net, 3, 5, 20);
    pipe(net, 4, 3, 7);
    pipe(net, 4, 5, 4);
    net.finish();
    FlowRunner fl(&net, 0, 5);
    T.check(!fl.play(AlgoRunner::MOVE_VERTEX, 5), "Flow: jumping to the sink without a path is refused");
    T.check(!fl.play(AlgoRunner::MOVE_ANSWER, 1), "Flow: 'No path left' while a path exists is refused");
    T.check(fl.runToEnd(300) && fl.verify(why), "Flow runner: Run finishes and passes validation");
    T.check(fl.flowValue() == 23 && fl.cutCapacity() == 23, "Flow runner: max flow 23 equals the cut capacity");

    Graph weak;
    makeVertices(weak, 5);
    undirected(weak, 0, 1, 1);
    undirected(weak, 1, 2, 1);
    undirected(weak, 2, 0, 1);
    undirected(weak, 2, 3, 1);
    undirected(weak, 3, 4, 1);
    weak.finish();
    CutSelectRunner cs(&weak);
    T.check(!cs.play(AlgoRunner::MOVE_VERTEX, 0), "Weak points: a vertex that does not split the map is refused");
    T.check(!cs.play(AlgoRunner::MOVE_EDGE, 0), "Weak points: a street inside a loop is refused");
    T.check(cs.runToEnd(50) && cs.verify(why), "Weak points: all articulation points and bridges are found");
    T.check(cs.criticalVertexCount() == 2 && cs.criticalEdgeCount() == 2, "two articulation points and two bridges");

    Graph rep;
    makeVertices(rep, 4);
    directedEdge(rep, 0, 1, 1);
    directedEdge(rep, 0, 2, 1);
    directedEdge(rep, 2, 3, 1);
    rep.finish();
    QuestionRunner q(&rep, true);
    q.addQuestion(QuestionRunner::Q_OUT_DEGREE, 0, 0);
    q.addQuestion(QuestionRunner::Q_MATRIX, 1, 0);
    q.addQuestion(QuestionRunner::Q_EDGE_COUNT, 0, 0);
    T.check(!q.play(AlgoRunner::MOVE_ANSWER, 5), "Questions: a wrong answer is refused");
    T.check(q.play(AlgoRunner::MOVE_ANSWER, 2), "Questions: out-degree of A is 2");
    T.check(q.play(AlgoRunner::MOVE_ANSWER, 0), "Questions: matrix entry (B, A) is 0 for a one-way street");
    T.check(q.play(AlgoRunner::MOVE_ANSWER, 3) && q.isFinished() && q.verify(why), "Questions: edge list has 3 lines");

    RouteRunner rt(&weighted, 0, 4);
    T.check(RouteRunner::bestCost(&weighted, 0, 4) == 7, "route reference cost");
    T.check(!rt.play(AlgoRunner::MOVE_VERTEX, 4), "Route: a vertex that is not a neighbour is refused");
    T.check(rt.runToEnd(50) && rt.routeCost() == 7 && rt.verify(why), "Route: the canonical walk is optimal");
}

// ================================================================ 3. missions (filled in below)

static void testMissions(Tester& T);

int main(int argc, char** argv)
{
    Tester T;
    if (argc > 1)
    {
        T.reportFile = fopen(argv[1], "w");
        if (T.reportFile != 0)
        {
            fprintf(T.reportFile, "Vault Heist: The Escape Network - test report\n");
        }
    }

    testContainers(T);
    testRepresentations(T);
    testTraversal(T);
    testComponentsAndCycles(T);
    testDijkstra(T);
    testBellmanFord(T);
    testSpanningTrees(T);
    testOrderAndColour(T);
    testCuts(T);
    testFlow(T);
    testRandomised(T);
    testRunners(T);
    testMissions(T);

    printf("\n========================================\n");
    printf("TOTAL: %d passed, %d failed\n", T.passed, T.failed);
    if (T.reportFile != 0)
    {
        fprintf(T.reportFile, "\n========================================\nTOTAL: %d passed, %d failed\n", T.passed, T.failed);
        fclose(T.reportFile);
    }
    return T.failed == 0 ? 0 : 1;
}

// Plays every mission the way a perfect player would: always the correct move, by clicking.
static void playPerfect(MissionSession& s)
{
    int guard = 0;
    while (!s.isFinished() && guard < 600)
    {
        int kind = AlgoRunner::MOVE_NONE;
        int id = 0;
        s.current()->canonical(kind, id);
        if (kind == AlgoRunner::MOVE_NONE)
        {
            break;
        }
        s.play(kind, id);
        guard++;
    }
}

// One input that the current stage refuses (a wrong choice), or MOVE_NONE if none was found.
static bool findWrongMove(const MissionSession& s, int& kind, int& id)
{
    const AlgoRunner* r = s.current();
    int mask = r->inputMask();
    const Graph* g = s.graph();
    if ((mask & AlgoRunner::MASK_ANSWER) != 0)
    {
        for (int v = -3; v < 40; v++)
        {
            if (!r->isLegal(AlgoRunner::MOVE_ANSWER, v))
            {
                kind = AlgoRunner::MOVE_ANSWER;
                id = v;
                return true;
            }
        }
    }
    if ((mask & AlgoRunner::MASK_ACCEPT) != 0)
    {
        int ck = AlgoRunner::MOVE_NONE;
        int ci = 0;
        r->canonical(ck, ci);
        kind = (ck == AlgoRunner::MOVE_ACCEPT) ? AlgoRunner::MOVE_REJECT : AlgoRunner::MOVE_ACCEPT;
        id = 0;
        return true;
    }
    if ((mask & AlgoRunner::MASK_VERTEX) != 0)
    {
        for (int v = 0; v < g->vertexCount(); v++)
        {
            if (!r->isLegal(AlgoRunner::MOVE_VERTEX, v))
            {
                kind = AlgoRunner::MOVE_VERTEX;
                id = v;
                return true;
            }
        }
    }
    if ((mask & AlgoRunner::MASK_EDGE) != 0)
    {
        for (int e = 0; e < g->edgeCount(); e++)
        {
            if (!r->isLegal(AlgoRunner::MOVE_EDGE, e))
            {
                kind = AlgoRunner::MOVE_EDGE;
                id = e;
                return true;
            }
        }
    }
    return false;
}

static void testReferenceOutcomes(Tester& T)
{
    T.section("Predefined reference outcomes (EXPECT lines)");
    LevelManager lm;
    T.check(lm.load("levels/escape_levels.txt"), "the levels file loads and every EXPECT agrees with the oracles");
    T.check(lm.get(LevelManager::indexOf(2, 1))->expected(0, "cost") == 17, "2.1 reference route cost is 17");
    T.check(lm.get(LevelManager::indexOf(2, 2))->expected(1, "negcycle") == 1, "2.2 round 2 reference: negative cycle reachable");
    T.check(lm.get(LevelManager::indexOf(3, 1))->expected(0, "weight") == 39, "3.1 reference MST weight is 39");
    T.check(lm.get(LevelManager::indexOf(3, 2))->expected(0, "weight") == 17, "3.2 reference MST weight is 17");
    T.check(lm.get(LevelManager::indexOf(5, 2))->expected(0, "flow") == 23, "5.2 reference max flow is 23");
    T.check(lm.get(LevelManager::indexOf(4, 2))->expected(1, "bipartite") == 0, "4.2 round 2 reference: not bipartite");
    // a deliberately wrong expectation must be rejected
    FILE* in = fopen("levels/escape_levels.txt", "r");
    FILE* out = fopen("saves/_wrong_expect.txt", "w");
    if (in != 0 && out != 0)
    {
        char line[512];
        while (fgets(line, 512, in) != 0)
        {
            if (std::string(line).find("EXPECT 0 flow 23") == 0)
            {
                fputs("EXPECT 0 flow 24\n", out);
            }
            else
            {
                fputs(line, out);
            }
        }
    }
    if (in != 0)
    {
        fclose(in);
    }
    if (out != 0)
    {
        fclose(out);
    }
    LevelManager bad;
    T.check(!bad.load("saves/_wrong_expect.txt"), "a wrong EXPECT value is rejected when the file loads");
    remove("saves/_wrong_expect.txt");
    // the session uses the stored reference for its heat budget
    MissionSession s(lm.get(LevelManager::indexOf(2, 1)));
    T.check(s.capacity() == ScoreManager::routeCapacity(17), "mission 2.1 heat budget comes from the stored reference");
}

static void testMissions(Tester& T)
{
    testReferenceOutcomes(T);
    T.section("ScoreManager: heat and stars");
    ScoreManager sc;
    T.check(ScoreManager::routeCapacity(7) == 13, "heat capacity: ceil(1.5 x 7) + 2 = 13");
    T.check(ScoreManager::routeCapacity(10) == 17, "heat capacity: ceil(1.5 x 10) + 2 = 17");
    T.check(ScoreManager::routeCapacity(0) == 2, "heat capacity of a zero-cost route is 2");
    sc.start(true, 7);
    T.check(sc.capacity() == 13 && sc.heat() == 0, "a route mission uses the route formula");
    sc.addRouteHeat(4);
    sc.addRouteHeat(-5);
    T.check(sc.heat() == 4, "route heat adds the travel cost; a negative cost never lowers it");
    sc.addMistake();
    T.check(sc.heat() == 4 + ScoreManager::MISTAKE_PENALTY && sc.mistakes() == 1, "a mistake adds the penalty");
    sc.start(true, 7);
    T.check(sc.stars(true, 7) == 3, "route: optimal cost and no mistakes = 3 stars");
    T.check(sc.stars(true, 8) == 2, "route: cost 8 is within 1.25 x 7 = 8.75, no mistakes = 2 stars");
    T.check(sc.stars(true, 9) == 1, "route: cost 9 (over 1.25 x reference) = 1 star");
    sc.addMistake();
    T.check(sc.stars(true, 8) == 2 && sc.stars(true, 7) == 2, "route: within 1.25 x reference and one mistake = 2 stars");
    sc.addMistake();
    T.check(sc.stars(true, 7) == 1, "route: two mistakes cap the stars at 1");
    T.check(sc.stars(false, 7) == 0, "an invalid result gives 0 stars");
    sc.start(true, 7);
    sc.markAssisted();
    T.check(sc.stars(true, 7) == 1, "assisted play (Step / Run) gives at most 1 star");
    sc.start(false, 0);
    T.check(sc.capacity() == ScoreManager::SELECTION_BUDGET, "a selection mission does not use the route formula");
    T.check(sc.stars(true, 0) == 3, "selection: no mistakes = 3 stars");
    sc.addMistake();
    sc.addMistake();
    T.check(sc.stars(true, 0) == 2, "selection: two mistakes = 2 stars");
    sc.addMistake();
    T.check(sc.stars(true, 0) == 1, "selection: three mistakes = 1 star");
    sc.addMistake();
    T.check(!sc.isExhausted() && sc.stars(true, 0) == 1, "selection: the budget of 4 is not yet exceeded");
    sc.addMistake();
    T.check(sc.isExhausted() && sc.stars(true, 0) == 0, "selection: the fifth mistake exhausts the budget = 0 stars");
    sc.start(false, 0);
    sc.addHint();
    T.check(sc.hints() == 1 && sc.mistakes() == 1, "a hint is paid for like one mistake");

    T.section("LevelManager and the ten graphs");
    LevelManager lm;
    bool loaded = lm.load("levels/escape_levels.txt");
    T.check(loaded, "levels/escape_levels.txt loads and every mission passes its checks");
    if (!loaded)
    {
        T.note(lm.getError().c_str());
        return;
    }
    T.check(lm.levelCount() == 10, "ten missions");
    T.check(LevelManager::indexOf(1, 1) == 0 && LevelManager::indexOf(5, 2) == 9, "level numbers map to indexes 0..9");
    bool actsOk = true;
    bool coordsOk = true;
    bool textOk = true;
    for (int i = 0; i < 10; i++)
    {
        const LevelData* d = lm.get(i);
        if (d->act != i / 2 + 1 || d->level != i % 2 + 1)
        {
            actsOk = false;
        }
        for (int r = 0; r < d->roundCount; r++)
        {
            const Graph& g = d->graphs[r];
            for (int v = 0; v < g.vertexCount(); v++)
            {
                if (g.x(v) < 20 || g.x(v) > 680 || g.y(v) < 20 || g.y(v) > 420)
                {
                    coordsOk = false;
                }
            }
        }
        if (d->title.empty() || d->mission.empty() || d->explanation.empty() || d->hint.empty())
        {
            textOk = false;
        }
    }
    T.check(actsOk, "five acts with two missions each, in order");
    T.check(coordsOk, "every vertex has fixed coordinates inside the canvas");
    T.check(textOk, "every mission has a title, instructions, a hint and an explanation");
    T.check(lm.get(1)->kind == LevelData::K_TRAVERSAL && lm.get(3)->kind == LevelData::K_BELLMAN, "mission kinds are read");
    T.check(lm.get(3)->roundCount == 2 && lm.get(6)->roundCount == 2 && lm.get(7)->roundCount == 2, "2.2, 4.1 and 4.2 have two rounds");
    T.check(lm.get(2)->graphs[0].hasNegativeWeight() == false, "Dijkstra mission has no negative weight");
    T.check(lm.get(3)->graphs[0].hasNegativeWeight() && lm.get(3)->graphs[1].hasNegativeWeight(), "Bellman-Ford mission has negative streets in both rounds");
    {
        int dist[Graph::MAX_V];
        int par[Graph::MAX_V];
        T.check(GraphAlgorithms::bellmanFord(lm.get(3)->graphs[0], lm.get(3)->start, dist, par) == GraphAlgorithms::BF_OK, "2.2 round 1: negative street, no negative cycle");
        T.check(GraphAlgorithms::bellmanFord(lm.get(3)->graphs[1], lm.get(3)->start, dist, par) == GraphAlgorithms::BF_NEGATIVE_CYCLE, "2.2 round 2: a negative cycle reachable from the source");
    }
    T.check(!Validator::hasDirectedCycle(lm.get(6)->graphs[0]) && Validator::hasDirectedCycle(lm.get(6)->graphs[1]), "4.1: round 1 is a DAG, round 2 has a directed cycle");
    T.check(Validator::isBipartiteOracle(lm.get(7)->graphs[0]) && !Validator::isBipartiteOracle(lm.get(7)->graphs[1]), "4.2: round 1 is bipartite, round 2 has an odd cycle");
    T.check(lm.get(9)->graphs[0].isDirected(), "5.2 is a directed capacity network");

    T.section("Missions played by a perfect player (clicks only)");
    bool allWon = true;
    bool allThree = true;
    bool allValid = true;
    for (int i = 0; i < 10; i++)
    {
        MissionSession s(lm.get(i));
        playPerfect(s);
        if (!s.isFinished() || !s.hasWon())
        {
            allWon = false;
        }
        if (s.stars() != 3 || s.mistakes() != 0)
        {
            allThree = false;
        }
        if (s.referenceAnswer().empty() || s.failure() != "")
        {
            allValid = false;
        }
        std::string line = "mission " + std::to_string(lm.get(i)->act) + "." + std::to_string(lm.get(i)->level);
        line += ": " + std::to_string(s.moves()) + " moves, heat " + std::to_string(s.heat()) + "/" + std::to_string(s.capacity()) + ", " + std::to_string(s.stars()) + " stars";
        T.note(line.c_str());
    }
    T.check(allWon, "all ten missions can be completed");
    T.check(allThree, "a perfect player gets 3 stars and 0 mistakes on all ten missions");
    T.check(allValid, "every finished mission passed independent validation and has a reference answer");

    T.section("Missions played with Run (assisted)");
    bool runWon = true;
    bool runOne = true;
    for (int i = 0; i < 10; i++)
    {
        MissionSession s(lm.get(i));
        int guard = 0;
        while (!s.isFinished() && guard < 20)
        {
            s.run();
            guard++;
        }
        if (!s.hasWon())
        {
            runWon = false;
        }
        if (s.stars() != 1 || !s.usedAssist())
        {
            runOne = false;
        }
    }
    T.check(runWon, "Run completes every mission (stage by stage)");
    T.check(runOne, "assisted missions give exactly 1 star");
    {
        MissionSession s(lm.get(4));
        int r = s.step();
        T.check(r == MissionSession::R_OK && s.moves() == 1 && s.usedAssist(), "Step makes exactly one correct move");
    }

    T.section("Mistakes, heat, hints, restart");
    {
        MissionSession s(lm.get(4));
        int kind = 0;
        int id = 0;
        T.check(findWrongMove(s, kind, id), "3.1: a wrong choice exists");
        int r = s.play(kind, id);
        T.check(r == MissionSession::R_MISTAKE && s.mistakes() == 1 && s.heat() == 1, "a wrong choice is a mistake and adds heat");
        T.check(s.moves() == 0, "a wrong choice does not change the algorithm state");
        int before = s.heat();
        std::string text = s.hint(kind, id);
        T.check(!text.empty() && s.heat() == before + 1 && s.moves() == 0, "a hint names the next move, costs 1 heat and changes nothing");
        T.check(s.play(kind, id) == MissionSession::R_OK, "the hinted move is accepted");
        s.restart();
        T.check(s.heat() == 0 && s.mistakes() == 0 && s.moves() == 0 && !s.isFinished() && s.stageNumber() == 1, "Restart restores the initial mission state");
        int wrongKind = 0;
        int wrongId = 0;
        int last = MissionSession::R_MISTAKE;
        int count = 0;
        while (last == MissionSession::R_MISTAKE && count < 20)
        {
            if (!findWrongMove(s, wrongKind, wrongId))
            {
                break;
            }
            last = s.play(wrongKind, wrongId);
            count++;
        }
        T.check(last == MissionSession::R_LOST && s.isFinished() && !s.hasWon() && s.stars() == 0, "too many mistakes exhaust the heat budget: 0 stars");
        T.check(s.play(AlgoRunner::MOVE_ACCEPT, 0) == MissionSession::R_IGNORED, "no input is used after the mission is over");
        s.restart();
        T.check(!s.isFinished() && s.heat() == 0, "after a failure the mission can be restarted");
    }
    {
        MissionSession s(lm.get(4));
        T.check(s.play(AlgoRunner::MOVE_VERTEX, 0) == MissionSession::R_IGNORED && s.mistakes() == 0, "an input the stage does not use is ignored (no mistake)");
    }

    T.section("Route mission 2.1: heat from travel cost");
    {
        MissionSession s(lm.get(2));
        int ref = RouteRunner::bestCost(&lm.get(2)->graphs[0], lm.get(2)->start, lm.get(2)->target);
        T.check(s.capacity() == ScoreManager::routeCapacity(ref), "the route budget is ceil(1.5 x optimal) + 2");
        int guard = 0;
        while (!s.isFinished() && s.stageNumber() == 1 && guard < 100)
        {
            int kind = 0;
            int id = 0;
            s.current()->canonical(kind, id);
            s.play(kind, id);
            guard++;
        }
        T.check(s.stageNumber() == 2 && s.heat() == 0, "the Dijkstra stage adds no heat when played correctly");
        guard = 0;
        while (!s.isFinished() && guard < 100)
        {
            int kind = 0;
            int id = 0;
            s.current()->canonical(kind, id);
            s.play(kind, id);
            guard++;
        }
        T.check(s.hasWon() && s.heat() == ref && s.stars() == 3, "driving the optimal route: heat equals the optimal cost, 3 stars");
    }
    T.section("Selection mission 2.2: heat is a separate non-negative penalty");
    {
        MissionSession s(lm.get(3));
        T.check(s.capacity() == ScoreManager::SELECTION_BUDGET, "2.2 does not use the route formula");
        int kind = 0;
        int id = 0;
        if (findWrongMove(s, kind, id))
        {
            s.play(kind, id);
        }
        T.check(s.heat() == s.mistakes() && s.heat() >= 0, "heat comes only from the mistake penalty, never from a negative weight");
    }

    T.section("Execution record and progress");
    {
        MissionSession s(lm.get(1));
        playPerfect(s);
        bool hasStage = false;
        for (int i = 0; i < s.logLines(); i++)
        {
            if (s.logLine(i).find("Stage finished and validated") != std::string::npos)
            {
                hasStage = true;
            }
        }
        T.check(s.logLines() > 10 && hasStage, "the session keeps an execution record with the validated stages");
    }
    {
        int stars[10] = {3, 2, 1, 0, 0, 0, 0, 0, 0, 0};
        std::string text = SaveManager::format(stars, 10);
        int back[10];
        T.check(SaveManager::parse(text, back, 10) && back[0] == 3 && back[1] == 2 && back[2] == 1, "save text round trip keeps the stars");
        T.check(!SaveManager::parse("WRONG 1\n0 0 0 0 0 0 0 0 0 0\n", back, 10), "a wrong header is refused");
        T.check(!SaveManager::parse("ESCAPE 1\n0 0 0\n", back, 10), "a short list of stars is refused");
        T.check(!SaveManager::parse("ESCAPE 1\n0 0 0 0 0 0 0 0 0 7\n", back, 10), "a star value above 3 is refused");
        T.check(lm.recordResult(0, 2) && !lm.recordResult(0, 1) && lm.getStars(0) == 2, "the best result is kept");
        lm.recordResult(1, 3);
        T.check(lm.totalStars() == 5 && lm.clearedCount() == 2, "total stars and cleared missions");
        T.check(lm.saveProgress("saves/test_progress.txt"), "progress is saved to a file");
        LevelManager other;
        other.load("levels/escape_levels.txt");
        T.check(other.loadProgress("saves/test_progress.txt") && other.getStars(0) == 2 && other.getStars(1) == 3, "progress is loaded from a file");
        remove("saves/test_progress.txt");
    }
}
