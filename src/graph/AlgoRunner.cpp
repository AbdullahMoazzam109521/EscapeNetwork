#include "AlgoRunner.h"

AlgoRunner::AlgoRunner(const Graph* g)
{
    graph = g;
    done = false;
    validInput = true;
    moveCount = 0;
    clearStates();
}

AlgoRunner::~AlgoRunner()
{
}

void AlgoRunner::clearStates()
{
    for (int i = 0; i < Graph::MAX_V; i++)
    {
        vState[i] = VS_NEUTRAL;
    }
    for (int i = 0; i < Graph::MAX_E; i++)
    {
        eState[i] = VS_NEUTRAL;
    }
}

std::string AlgoRunner::name(int v) const
{
    return graph->label(v);
}

std::string AlgoRunner::vertexTag(int v) const
{
    return "";
}

std::string AlgoRunner::edgeTag(int e) const
{
    return "";
}

int AlgoRunner::vertexGroup(int v) const
{
    return -1;
}

int AlgoRunner::currentEdge() const
{
    return -1;
}

int AlgoRunner::lastHeat() const
{
    return 0;
}

int AlgoRunner::answerCount() const
{
    return 0;
}

int AlgoRunner::answerValue(int i) const
{
    return 0;
}

std::string AlgoRunner::answerLabel(int i) const
{
    return "";
}

bool AlgoRunner::isFinished() const
{
    return done;
}

bool AlgoRunner::isInputValid() const
{
    return validInput;
}

int AlgoRunner::vertexState(int v) const
{
    return vState[v];
}

int AlgoRunner::edgeState(int e) const
{
    return eState[e];
}

const std::string& AlgoRunner::lastNote() const
{
    return note;
}

int AlgoRunner::moves() const
{
    return moveCount;
}

const Graph* AlgoRunner::getGraph() const
{
    return graph;
}

bool AlgoRunner::play(int kind, int id)
{
    if (done)
    {
        return false;
    }
    if (!isLegal(kind, id))
    {
        return false;
    }
    apply(kind, id);
    moveCount++;
    return true;
}

bool AlgoRunner::autoMove()
{
    if (done)
    {
        return false;
    }
    int kind = MOVE_NONE;
    int id = 0;
    canonical(kind, id);
    if (kind == MOVE_NONE)
    {
        return false;
    }
    return play(kind, id);
}

bool AlgoRunner::runToEnd(int maxMoves)
{
    int count = 0;
    while (!done && count < maxMoves)
    {
        if (!autoMove())
        {
            break;
        }
        count++;
    }
    return done;
}
