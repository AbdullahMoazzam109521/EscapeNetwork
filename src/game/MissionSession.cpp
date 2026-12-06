#include "MissionSession.h"
#include "../graph/TraversalRunners.h"
#include "../graph/PathRunners.h"
#include "../graph/TreeRunners.h"
#include "../graph/OrderRunners.h"
#include "../graph/FlowRunners.h"
#include "../graph/QuestionRunner.h"

MissionSession::MissionSession(const LevelData* level)
{
    data = level;
    runner = 0;
    stageTotal = 0;
    stage = 0;
    finished = false;
    won = false;
    starCount = 0;
    routeCost = 0;
    movesMade = 0;
    logCount = 0;
    buildStages();
    restart();
}

MissionSession::~MissionSession()
{
    delete runner;
}

void MissionSession::buildStages()
{
    stageTotal = 0;
    int kind = data->kind;
    if (kind == LevelData::K_QUESTIONS)
    {
        stageType[stageTotal] = ST_QUESTIONS;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else if (kind == LevelData::K_TRAVERSAL)
    {
        stageType[stageTotal] = ST_BFS;
        stageRound[stageTotal] = 0;
        stageTotal++;
        stageType[stageTotal] = ST_DFS;
        stageRound[stageTotal] = 0;
        stageTotal++;
        stageType[stageTotal] = ST_AFTER_QUESTIONS;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else if (kind == LevelData::K_DIJKSTRA)
    {
        stageType[stageTotal] = ST_DIJKSTRA;
        stageRound[stageTotal] = 0;
        stageTotal++;
        stageType[stageTotal] = ST_ROUTE;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else if (kind == LevelData::K_KRUSKAL)
    {
        stageType[stageTotal] = ST_KRUSKAL;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else if (kind == LevelData::K_PRIM)
    {
        stageType[stageTotal] = ST_PRIM;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else if (kind == LevelData::K_CUTS)
    {
        stageType[stageTotal] = ST_CUT_DFS;
        stageRound[stageTotal] = 0;
        stageTotal++;
        stageType[stageTotal] = ST_CUT_SELECT;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else if (kind == LevelData::K_FLOW)
    {
        stageType[stageTotal] = ST_FLOW;
        stageRound[stageTotal] = 0;
        stageTotal++;
    }
    else
    {
        int type = ST_BELLMAN;
        if (kind == LevelData::K_TOPO)
        {
            type = ST_TOPO;
        }
        else if (kind == LevelData::K_BIPARTITE)
        {
            type = ST_BIPARTITE;
        }
        for (int r = 0; r < data->roundCount && stageTotal < MAX_STAGES; r++)
        {
            stageType[stageTotal] = type;
            stageRound[stageTotal] = r;
            stageTotal++;
        }
    }
}

void MissionSession::restart()
{
    finished = false;
    won = false;
    starCount = 0;
    routeCost = 0;
    movesMade = 0;
    failReason = "";
    reference = "";
    logCount = 0;
    stage = 0;
    int ref = 0;
    bool route = data->isRoute();
    if (route)
    {
        ref = data->expected(0, "cost");
    }
    score.start(route, ref);
    loadStage(0);
    addLog("Mission " + std::to_string(data->act) + "." + std::to_string(data->level) + " - " + data->title + " started.");
}

void MissionSession::loadStage(int index)
{
    delete runner;
    runner = 0;
    stage = index;
    const Graph* g = &data->graphs[stageRound[index]];
    int type = stageType[index];
    if (type == ST_QUESTIONS || type == ST_AFTER_QUESTIONS)
    {
        QuestionRunner* q = new QuestionRunner(g, type == ST_QUESTIONS);
        for (int i = 0; i < data->questionCount; i++)
        {
            q->addQuestion(data->questionKind[i], data->questionA[i], data->questionB[i]);
        }
        q->restart();
        runner = q;
    }
    else if (type == ST_BFS)
    {
        runner = new BfsRunner(g, data->start);
    }
    else if (type == ST_DFS)
    {
        runner = new DfsRunner(g, data->start, true);
    }
    else if (type == ST_CUT_DFS)
    {
        runner = new DfsRunner(g, data->start, true);
    }
    else if (type == ST_DIJKSTRA)
    {
        runner = new DijkstraRunner(g, data->start);
    }
    else if (type == ST_ROUTE)
    {
        runner = new RouteRunner(g, data->start, data->target);
    }
    else if (type == ST_BELLMAN)
    {
        runner = new BellmanFordRunner(g, data->start);
    }
    else if (type == ST_KRUSKAL)
    {
        runner = new KruskalRunner(g);
    }
    else if (type == ST_PRIM)
    {
        runner = new PrimRunner(g, data->start);
    }
    else if (type == ST_TOPO)
    {
        runner = new TopoRunner(g);
    }
    else if (type == ST_BIPARTITE)
    {
        runner = new BipartiteRunner(g);
    }
    else if (type == ST_CUT_SELECT)
    {
        runner = new CutSelectRunner(g);
    }
    else
    {
        runner = new FlowRunner(g, data->start, data->target);
    }
    runner->restart();
}

void MissionSession::addLog(const std::string& text)
{
    if (logCount < MAX_LOG)
    {
        log[logCount] = text;
        logCount++;
    }
}

const LevelData* MissionSession::level() const
{
    return data;
}

const AlgoRunner* MissionSession::current() const
{
    return runner;
}

const Graph* MissionSession::graph() const
{
    return &data->graphs[stageRound[stage]];
}

int MissionSession::stageNumber() const
{
    return stage + 1;
}

int MissionSession::stageCount() const
{
    return stageTotal;
}

std::string MissionSession::stageName() const
{
    return runner->title();
}

int MissionSession::roundNumber() const
{
    return stageRound[stage] + 1;
}

int MissionSession::roundCount() const
{
    return data->roundCount;
}

const ScoreManager& MissionSession::scoring() const
{
    return score;
}

int MissionSession::heat() const
{
    return score.heat();
}

int MissionSession::capacity() const
{
    return score.capacity();
}

int MissionSession::mistakes() const
{
    return score.mistakes();
}

int MissionSession::moves() const
{
    return movesMade;
}

bool MissionSession::isFinished() const
{
    return finished;
}

bool MissionSession::hasWon() const
{
    return won;
}

int MissionSession::stars() const
{
    return starCount;
}

const std::string& MissionSession::failure() const
{
    return failReason;
}

const std::string& MissionSession::referenceAnswer() const
{
    return reference;
}

const std::string& MissionSession::explanation() const
{
    return data->explanation;
}

bool MissionSession::usedAssist() const
{
    return score.isAssisted();
}

bool MissionSession::accepts(int kind) const
{
    int mask = runner->inputMask();
    if (kind == AlgoRunner::MOVE_VERTEX)
    {
        return (mask & AlgoRunner::MASK_VERTEX) != 0;
    }
    if (kind == AlgoRunner::MOVE_EDGE)
    {
        return (mask & AlgoRunner::MASK_EDGE) != 0;
    }
    if (kind == AlgoRunner::MOVE_ACCEPT || kind == AlgoRunner::MOVE_REJECT)
    {
        return (mask & AlgoRunner::MASK_ACCEPT) != 0;
    }
    if (kind == AlgoRunner::MOVE_ANSWER)
    {
        return (mask & AlgoRunner::MASK_ANSWER) != 0;
    }
    return false;
}

int MissionSession::finishMission(bool success, const std::string& reason)
{
    finished = true;
    won = success;
    failReason = reason;
    if (success)
    {
        starCount = score.stars(true, routeCost);
        addLog("Mission complete: " + std::to_string(starCount) + " star(s), heat " + std::to_string(score.heat()) + "/" + std::to_string(score.capacity()) + ", mistakes " + std::to_string(score.mistakes()) + ".");
        return R_WON;
    }
    starCount = 0;
    addLog("Mission failed: " + reason);
    return R_LOST;
}

int MissionSession::finishStage()
{
    std::string why;
    bool valid = runner->verify(why);
    if (!valid)
    {
        return finishMission(false, "The result failed validation: " + why);
    }
    int type = stageType[stage];
    if (type == ST_ROUTE)
    {
        routeCost = ((const RouteRunner*)runner)->routeCost();
    }
    std::string label = runner->title();
    if (data->roundCount > 1)
    {
        label += " (round " + std::to_string(stageRound[stage] + 1) + ")";
    }
    reference += label + ": " + runner->resultText() + "\n";
    addLog("Stage finished and validated: " + label + ".");
    if (stage + 1 < stageTotal)
    {
        loadStage(stage + 1);
        addLog("Next stage: " + runner->title() + ".");
        return R_STAGE;
    }
    return finishMission(true, "");
}

int MissionSession::play(int kind, int id)
{
    if (finished)
    {
        return R_IGNORED;
    }
    if (!accepts(kind))
    {
        return R_IGNORED;
    }
    std::string text = describeMove(kind, id);
    if (!runner->play(kind, id))
    {
        score.addMistake();
        addLog("Mistake: " + text + " is not correct here. Heat " + std::to_string(score.heat()) + "/" + std::to_string(score.capacity()) + ".");
        if (score.isExhausted())
        {
            return finishMission(false, "The heat budget is used up.");
        }
        return R_MISTAKE;
    }
    movesMade++;
    score.addRouteHeat(runner->lastHeat());
    addLog("Move " + std::to_string(movesMade) + ": " + text + ". " + runner->lastNote());
    if (score.isExhausted())
    {
        return finishMission(false, "The heat budget is used up.");
    }
    if (runner->isFinished())
    {
        return finishStage();
    }
    return R_OK;
}

int MissionSession::step()
{
    if (finished)
    {
        return R_IGNORED;
    }
    int kind = AlgoRunner::MOVE_NONE;
    int id = 0;
    runner->canonical(kind, id);
    if (kind == AlgoRunner::MOVE_NONE)
    {
        return R_IGNORED;
    }
    score.markAssisted();
    return play(kind, id);
}

int MissionSession::run()
{
    if (finished)
    {
        return R_IGNORED;
    }
    int startStage = stage;
    int result = R_IGNORED;
    int guard = 0;
    while (!finished && stage == startStage && guard < 500)
    {
        result = step();
        guard++;
        if (result == R_IGNORED)
        {
            break;
        }
    }
    return result;
}

std::string MissionSession::hint(int& kind, int& id)
{
    kind = AlgoRunner::MOVE_NONE;
    id = 0;
    if (finished)
    {
        return "";
    }
    runner->canonical(kind, id);
    if (kind == AlgoRunner::MOVE_NONE)
    {
        return "";
    }
    score.addHint();
    addLog("Hint used (+1 mistake): " + describeMove(kind, id) + ".");
    if (score.isExhausted())
    {
        finishMission(false, "The heat budget is used up.");
    }
    return describeMove(kind, id);
}

std::string MissionSession::describeMove(int kind, int id) const
{
    const Graph* g = graph();
    if (kind == AlgoRunner::MOVE_VERTEX)
    {
        if (id >= 0 && id < g->vertexCount())
        {
            return "click district " + g->label(id);
        }
        return "click a district";
    }
    if (kind == AlgoRunner::MOVE_EDGE)
    {
        if (id >= 0 && id < g->edgeCount())
        {
            return "click street " + g->label(g->edgeFrom(id)) + "-" + g->label(g->edgeTo(id));
        }
        return "click a street";
    }
    if (kind == AlgoRunner::MOVE_ACCEPT)
    {
        return "choose Accept";
    }
    if (kind == AlgoRunner::MOVE_REJECT)
    {
        return "choose Reject";
    }
    if (kind == AlgoRunner::MOVE_ANSWER)
    {
        for (int i = 0; i < runner->answerCount(); i++)
        {
            if (runner->answerValue(i) == id)
            {
                return "answer '" + runner->answerLabel(i) + "'";
            }
        }
        return "give an answer";
    }
    return "make a move";
}

int MissionSession::logLines() const
{
    return logCount;
}

const std::string& MissionSession::logLine(int i) const
{
    return log[i];
}
