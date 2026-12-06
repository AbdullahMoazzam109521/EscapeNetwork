# Test Report: Vault Heist, The Escape Network

Build: `EscapeNetworkTests` (x64). Command line equivalent: `g++ -std=c++17 tests/EscapeTests.cpp src/common/*.cpp src/graph/*.cpp src/game/*.cpp`.

**Result: 211 checks passed, 0 failed.** The full printed output (every check by name, inputs, expected and actual values) is in `docs/TEST_OUTPUT.txt`.

## 1. Required cases (Deliverable 2, section 7)

| Algorithm | Cases covered | Test section |
|---|---|---|
| BFS / DFS | Connected graph, disconnected graph, single vertex; reachable set and valid traversal | BFS and DFS; randomised cross-checks |
| Components / cycle | Several components; tree (no cycle); graph with a cycle | Connected components and cycle detection |
| Dijkstra | Several candidate paths, unreachable vertex, zero-weight edge; negative weights rejected | Dijkstra |
| Bellman-Ford | Negative edge without negative cycle; reachable negative cycle; unreachable negative cycle | Bellman-Ford |
| MST (Kruskal, Prim) | Connected graph, equal weights; V-1 edges, connected, acyclic; both totals equal | Kruskal + Union-Find and Prim |
| Topological sort | DAG with several valid orders; directed graph with a cycle | Topological sort and bipartite check |
| Bipartite | Tree / even cycle; odd cycle | Topological sort and bipartite check |
| Bridges / articulation | Path graph, simple cycle, graph with no cut vertex; verified by remove-and-recount | Bridges and articulation points |
| Maximum flow | Network with several augmenting paths; capacity constraints, conservation, flow = min-cut | Maximum flow (Edmonds-Karp) |

Each test builds a small hand-worked graph, states the expected value in the test, and compares it with what the algorithm actually returned. Every algorithm is also checked against the independent validator (section 7.1 of the PDF): traversal parents are real edges; shortest-path routes sum to the reported distance; MST has V-1 edges, is connected and acyclic, and Kruskal = Prim; topological order respects every edge; bipartite colouring has no same-colour edge; bridges/cut vertices are confirmed by removal; flow obeys capacity and conservation and equals the min cut. A randomised set of 200 small graphs per algorithm cross-checks the fast algorithm against a brute-force one.

## 2. Results by section

| Section | Passed | Failed |
|---|---|---|
| Containers: IntArray, IntQueue, IntStack, MinHeap, UnionFind | 9 | 0 |
| Graph model: adjacency list, matrix, edge list | 9 | 0 |
| BFS and DFS | 13 | 0 |
| Connected components and cycle detection | 8 | 0 |
| Dijkstra | 7 | 0 |
| Bellman-Ford | 8 | 0 |
| Kruskal + Union-Find and Prim | 9 | 0 |
| Topological sort and bipartite check | 11 | 0 |
| Bridges and articulation points | 10 | 0 |
| Maximum flow (Edmonds-Karp) | 6 | 0 |
| Randomised cross-checks (200 small graphs per algorithm) | 5 | 0 |
| Step-by-step runners: the player decides, the runner checks | 42 | 0 |
| ScoreManager: heat and stars | 20 | 0 |
| LevelManager and the ten graphs | 15 | 0 |
| Missions played by a perfect player (clicks only) | 3 | 0 |
| Missions played with Run (assisted) | 3 | 0 |
| Mistakes, heat, hints, restart | 10 | 0 |
| Route mission 2.1: heat from travel cost | 3 | 0 |
| Selection mission 2.2: heat is a separate non-negative penalty | 2 | 0 |
| Execution record and progress | 9 | 0 |

## 3. Game-level checks

- A perfect player (clicks only) finishes all 10 missions with 3 stars and 0 mistakes.
- Run / Step (assisted play) finishes all 10 missions with 1 star at most.
- A wrong click is refused, adds heat, and never changes the algorithm state; hint costs 1 heat; restart restores the initial state; heat above capacity fails the mission.
- Route mission 2.1: heat grows by the travel cost, capacity = ceil(1.5 x best) + 2 = 28 for best cost 17. Selection missions: penalty 1 per mistake, budget 4.
- Progress saves and loads (round trip).

## 4. Execution evidence

`docs/EXECUTION_EVIDENCE.txt` (made by `EscapeNetworkEvidence`) shows, for all ten missions: the input graph, every move with the state change it caused, the final answer, the independent verification and the score.

## 5. Manual GUI checklist

| Check | Expected | Actual |
|---|---|---|
| Menu shows Start, Instructions, Exit | yes | yes |
| Campaign map shows 5 acts, 10 entries, completion and stars | yes | yes |
| Level screen shows mission text, canvas, heat bar, controls, state panel | yes | yes |
| Wrong click: red flash, shake, message, +1 heat | yes | yes |
| Step / Run / Restart / Hint work on every mission | yes | yes |
| Result screen shows stars, reference answer, explanation | yes | yes |
| Each state has a second cue besides colour (ring, dots, mark, line style) | yes | yes |
