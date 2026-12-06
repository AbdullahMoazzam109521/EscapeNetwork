#pragma once
#include <string>
#include "LevelData.h"
#include "ScoreManager.h"
#include "../graph/AlgoRunner.h"

// One play of one mission. It is the door between the interface and the rules:
// the interface sends the player's click (play), or asks for the next correct move (step / run);
// the session passes it to the algorithm runner of the current stage, collects heat and
// mistakes in the ScoreManager, moves to the next stage or round, validates the finished result
// with the runner's independent check, and decides the stars.
//
// A mission is a list of stages. Some missions have several (for example 1.2: BFS, DFS, questions;
// 2.1: Dijkstra, then the route; 5.1: DFS, then marking the weak points) and some have two rounds
// of the same stage (2.2, 4.1, 4.2: one graph without and one with the interesting case).
class MissionSession
{
public:
    // results of play / step / run
    static const int R_IGNORED = 0;     // mission already over, or this input is not used here
    static const int R_OK = 1;          // a legal move was made
    static const int R_MISTAKE = 2;     // illegal choice: one mistake, heat goes up
    static const int R_STAGE = 3;       // the stage was finished; the next one is loaded
    static const int R_WON = 4;         // the mission is complete
    static const int R_LOST = 5;        // heat budget exhausted or the result failed validation

    static const int MAX_STAGES = 8;
    static const int MAX_LOG = 400;

private:
    static const int ST_QUESTIONS = 0;
    static const int ST_BFS = 1;
    static const int ST_DFS = 2;
    static const int ST_AFTER_QUESTIONS = 3;
    static const int ST_DIJKSTRA = 4;
    static const int ST_ROUTE = 5;
    static const int ST_BELLMAN = 6;
    static const int ST_KRUSKAL = 7;
    static const int ST_PRIM = 8;
    static const int ST_TOPO = 9;
    static const int ST_BIPARTITE = 10;
    static const int ST_CUT_DFS = 11;
    static const int ST_CUT_SELECT = 12;
    static const int ST_FLOW = 13;

    const LevelData* data;
    ScoreManager score;
    AlgoRunner* runner;
    int stageType[MAX_STAGES];
    int stageRound[MAX_STAGES];
    int stageTotal;
    int stage;
    bool finished;
    bool won;
    int starCount;
    int routeCost;
    int movesMade;
    std::string failReason;
    std::string reference;          // reference answers of the finished stages
    std::string log[MAX_LOG];
    int logCount;

    MissionSession(const MissionSession& other);
    MissionSession& operator=(const MissionSession& other);

    void buildStages();
    void loadStage(int index);
    void addLog(const std::string& text);
    int finishStage();
    int finishMission(bool success, const std::string& reason);
    bool accepts(int kind) const;

public:
    MissionSession(const LevelData* level);
    ~MissionSession();

    void restart();

    // ---- what the interface shows
    const LevelData* level() const;
    const AlgoRunner* current() const;
    const Graph* graph() const;
    int stageNumber() const;            // 1-based
    int stageCount() const;
    std::string stageName() const;
    int roundNumber() const;            // 1-based round of the current stage
    int roundCount() const;
    const ScoreManager& scoring() const;
    int heat() const;
    int capacity() const;
    int mistakes() const;
    int moves() const;
    bool isFinished() const;
    bool hasWon() const;
    int stars() const;
    const std::string& failure() const;
    // reference answer in words (all finished stages) and the explanation of the mission
    const std::string& referenceAnswer() const;
    const std::string& explanation() const;
    bool usedAssist() const;

    // ---- player actions
    // kind is AlgoRunner::MOVE_VERTEX, MOVE_EDGE, MOVE_ACCEPT, MOVE_REJECT or MOVE_ANSWER.
    int play(int kind, int id);
    // one correct move of the current stage (counts as assisted play: at most 1 star)
    int step();
    // correct moves until the current stage is finished (or the mission ends)
    int run();
    // the next correct move as text; costs one mistake (heat). kind/id say what to click.
    std::string hint(int& kind, int& id);
    // text for a move, for example "click district C" or "choose Reject"
    std::string describeMove(int kind, int id) const;

    // ---- execution record (used as evidence in the report)
    int logLines() const;
    const std::string& logLine(int i) const;
};
