# Requirements checklist: Deliverable 2 brief against the project

| Brief | Requirement | Where it is met |
|---|---|---|
| 2.1 | Start at the Vault District, reach the Airfield; level cleared when result meets objective and passes validation | `levels/escape_levels.txt` (A = Vault District, route mission 2.1 ends at the Airfield); `MissionSession::finishStage` calls `runner->verify` (Validator) |
| 2.2 | Heat: route cost, separate non-negative penalty for Bellman-Ford, mistake penalty, capacity = ceil(1.5 x optimal) + 2 for route missions only | `ScoreManager` (`routeCapacity`, `MISTAKE_PENALTY`, `SELECTION_BUDGET`); tests "Route mission 2.1", "Selection mission 2.2" |
| 2.3 | 3 / 2 / 1 / 0 stars; non-route levels by mistakes | `ScoreManager::stars`; tests "ScoreManager: heat and stars" |
| 3 | Ten missions in five acts, rules per level; reference outcomes | `levels/escape_levels.txt`, `LevelManager` (loads and validates graphs and instructions; predefined reference outcomes are stored as `EXPECT` lines in the levels file, loaded into `LevelData`, re-checked against the independent `Validator` oracles at load time, and a wrong value rejects the file; the route heat budget uses the stored reference); tests "LevelManager and the ten graphs" and "Predefined reference outcomes" |
| 4.1 | Algorithm logic independent of the GUI, returns results / state updates | `src/graph` and `src/game` contain no SFML; runners return state through `panelLine`, `vertexState`, `edgeState` |
| 4.2 | Modules Graph, GraphAlgorithms, LevelManager, Renderer, StatePanel, ScoreManager, Validator, AnimationController | `Graph`, `GraphAlgorithms`, `LevelManager`, `Renderer`, `StatePanel`, `ScoreManager`, `Validator`, `AnimationController` |
| 4.3 | Vertex {id,label,x,y}, Edge {id,from,to,weight,capacity,directed}, adjacency list, stable ids | `Graph.h` |
| 5 | Ten algorithms with the stated complexity, Prim/Kruskal handle disconnected graphs | `GraphAlgorithms` (heap-based Dijkstra and Prim); report section 4 |
| 5.1 | BFS only unweighted; Dijkstra rejects negative; Bellman-Ford only reachable cycles; Kahn DAG only; bridges undirected | tests per algorithm; see TEST_REPORT.md |
| 6.1 | Main menu, campaign map (completion), level screen, result view | `AppMenu.cpp`, `AppLevel.cpp` |
| 6.2 | Run, Step, Restart, vertex/edge selection, hint | `AppLevel.cpp` buttons and keys |
| 6.3 | Visual states with a second cue besides colour; fixed coordinates | `Renderer`; coordinates in the level file |
| 7 / 7.1 | Tests per algorithm and validation checks | `tests/EscapeTests.cpp` (211 checks), `Validator` |
| 7.2 | Execution evidence: input, intermediate states, output, verification | `docs/EXECUTION_EVIDENCE.txt`, report section 7 |
| 8 | README, playable campaign, algorithms, test report, 4-6 page report | `README.md`, `docs/TEST_REPORT.md`, `docs/REPORT.pdf` (5 pages) |
