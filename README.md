# Vault Heist: The Escape Network (Deliverable 2)

A puzzle campaign about graph algorithms. Districts are vertices, streets are edges. In ten missions across five acts you carry out BFS, DFS, components and cycle detection, Dijkstra, Bellman-Ford, Kruskal with Union-Find, Prim with a binary heap, Kahn's topological sort, bipartite colouring, bridges and articulation points, and Edmonds-Karp maximum flow. You decide each move; the program checks it against the real algorithm.

Course: Data Structures (FAST-NUCES Islamabad). Section B. Roll numbers 25I-2060 and 25I-3091.

## 1. Setup (Windows, Visual Studio 2112/2026)

Requirements: Visual Studio with "Desktop development with C++", toolset v145 (or change it in the project properties), platform **x64**, and **SFML 2.5.1 (64-bit, Visual C++, dynamic)**.

1. Unzip the project. Open **`EscapeNetwork.sln`** (it must be opened from the solution file, because the projects use `$(SolutionDir)`).
2. Put SFML in `third_party\SFML` next to the solution, so that these exist:
   - `third_party\SFML\include\SFML\...`
   - `third_party\SFML\lib\sfml-graphics.lib` (and `-d` versions for Debug)
   - `third_party\SFML\bin\Debug\*.dll` and `third_party\SFML\bin\Release\*.dll`
   
   (Same layout as Deliverable 1. If your SFML is elsewhere, change **Include Directories** and **Library Directories** in the `EscapeNetwork` project properties.)
3. Choose **x64** and Debug or Release.

## 2. Run

- Set `EscapeNetwork` as the startup project and press **F5** (or Ctrl+F5). The working directory is the solution folder, so `levels/`, `assets/` and `saves/` are found.
- Tests: set `EscapeNetworkTests` as startup. Expected last line: `TOTAL: 211 passed, 0 failed`.
- Execution evidence: set `EscapeNetworkEvidence` as startup; it prints the full run of every algorithm (also saved in `docs/EXECUTION_EVIDENCE.txt`).

Command line (g++ / Linux / macOS):
```
g++ -std=c++17 tests/EscapeTests.cpp src/common/*.cpp src/graph/*.cpp src/game/*.cpp -o tests_run && ./tests_run
g++ -std=c++17 -Isfml/include EscapeNetwork/main.cpp src/common/*.cpp src/graph/*.cpp src/game/*.cpp src/gui/*.cpp -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -o EscapeNetwork
```

## 3. Controls

| Input | Action |
|---|---|
| Click a district or a street | Make the move the mission asks for (the algorithm checks it) |
| Accept / Reject buttons | Decide the current street (Kruskal) |
| Answer buttons | Questions (graph representations, counts, component and cycle questions, "No path left") |
| **Run** (Enter) | Play the algorithm to the end of the stage at an even pace (assisted: 1 star at most) |
| **Step** (Space) | Play one correct move (assisted) |
| **Restart** (R) | Restore the mission to its initial state |
| **Hint** (H) | Name the next move; costs 1 heat |
| M | Sound on / off |
| Esc | Back |

Heat: route missions add the travel cost of every street you drive (budget = ceil(1.5 x optimal) + 2); other missions add 1 per mistake (budget 4). Going over the budget fails the mission.
Stars: 3 = no mistakes and optimal, 2 = at most 1.25 x optimal and one mistake (selection missions: one or two mistakes), 1 = finished inside the budget. Assisted play: 1 star at most.

## 4. Project structure

```
EscapeNetwork.sln              solution (x64)
EscapeNetwork/                 game project + main.cpp (also has --shot options for screenshots)
EscapeNetworkTests/            test project
EscapeNetworkEvidence/         execution-evidence project
src/common/                    IntArray, IntQueue, IntStack, SeededRandom (no STL containers)
src/graph/                     Graph, GraphAlgorithms (the ten algorithms), MinHeap, UnionFind, Validator,
                               AlgoRunner + runner families (step-by-step player-driven versions)
src/game/                      LevelData, LevelManager, ScoreManager, MissionSession, SaveManager
src/gui/                       App (+AppMenu, AppLevel), Renderer, StatePanel, AnimationController, Theme, Ui, Assets, Sounds
levels/escape_levels.txt       the ten predefined graphs and mission text (fixed coordinates)
assets/                        backgrounds, fonts, sounds
tests/EscapeTests.cpp          211 checks;  tests/Evidence.cpp  execution evidence
docs/                          REPORT.pdf, TEST_REPORT.md, TEST_OUTPUT.txt, EXECUTION_EVIDENCE.txt, WORK_DIVISION.md
saves/                         progress.txt (created by the game)
```

Layers: `graph` (algorithms, no SFML) -> `game` (rules, heat, stars) -> `gui` (the only folder that includes SFML).

## 5. Course rules followed

No STL containers (only `std::string`), no templates, no enums (`static const int`), no global variables, no `<chrono>`, no threads. SFML is used only in `src/gui`.

## 6. Limitations

Fixed predefined graphs only (no editor, zoom or pan). Graphs are small (5 to 9 districts) so that every state fits on screen. Flow capacities are integers. The bridge and articulation rules are for undirected graphs, as the brief states.

## 7. Artwork and sound

The backgrounds, fonts and sound effects/music in `assets/` are the ones from Deliverable 1. The painted act maps, new splash picture and new sounds prepared for the final version can be dropped into `assets/` under the same file names later; no code change is needed (a missing picture falls back to a plain colour, a missing sound is skipped).
