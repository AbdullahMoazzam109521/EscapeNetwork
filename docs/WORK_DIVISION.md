# Work Division: Vault Heist, The Escape Network (Deliverable 2)

Two members, two branches (`member1-gui`, `member2-game`). Each member pushes from his own GitHub account. Pull requests are merged with "Create a merge commit".

| Member | Roll no. | Responsibility |
|---|---|---|
| Member 1 | 25I-2060 | Graph model, the algorithms, the SFML interface |
| Member 2 (Taha) | 25I-3091 | Levels, mission rules, scoring, saves, tests and evidence |

## Member 1: graph and algorithms, interface
**`src/graph`**: `Graph` (adjacency list, matrix, edge list), `GraphAlgorithms` (BFS, DFS, components, cycle detection, Dijkstra, Bellman-Ford, Kruskal, Prim, Kahn, bipartite, bridges and articulation points, Edmonds-Karp), `MinHeap`, `UnionFind`.
**`src/gui`**: `App`, `AppMenu`, `AppLevel`, `Renderer` (graph canvas, state cues, legend), `StatePanel` (queue, stack, distances, groups, flow), `AnimationController`, `Theme`, `Ui`, `Assets`, `Sounds`.
**Other**: `assets/`, `EscapeNetwork/` project and `main.cpp`.

## Member 2 (Taha): rules, levels, tests
**`src/graph`** (step-by-step layer): `AlgoRunner` and the runners (`TraversalRunners`, `PathRunners`, `TreeRunners`, `OrderRunners`, `FlowRunners`, `QuestionRunner`), `Validator` (independent correctness checks).
**`src/game`**: `LevelData`, `LevelManager` (loads and validates the ten graphs), `ScoreManager` (heat and stars), `MissionSession` (stages, rounds, hints, restart, execution log), `SaveManager`.
**`src/common`**: `IntArray`, `IntQueue`, `IntStack`, `SeededRandom`.
**Other**: `levels/escape_levels.txt`, `tests/EscapeTests.cpp` (202 checks), `tests/Evidence.cpp`, `docs/TEST_REPORT.md`, `docs/EXECUTION_EVIDENCE.txt`, README, report.

## Shared
Report writing: Member 1 sections 1 to 3 (architecture, representation, algorithms); Member 2 sections 4 to 7 (complexity checks, testing, evidence, limitations). Both read and run the whole project before submission.

## Course rules followed by both
No STL containers (only `std::string`), no templates, no enums, no global variables, no `<chrono>`, no threads. Only `src/gui` includes SFML.
