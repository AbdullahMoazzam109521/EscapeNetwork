// Prints the execution evidence used in the report (section 7.2):
// for every mission: the input graph, the algorithm's recorded moves,
// the final answer, the independent verification and the score.
#include <cstdio>
#include <string>
#include "../src/graph/AlgoRunner.h"
#include "../src/game/LevelManager.h"
#include "../src/game/MissionSession.h"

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

int main(int argc, char** argv)
{
    std::string path = (argc > 1) ? argv[1] : "levels/escape_levels.txt";
    LevelManager lm;
    if (!lm.load(path))
    {
        std::printf("cannot load %s\n", path.c_str());
        return 1;
    }
    for (int i = 0; i < lm.levelCount(); i++)
    {
        const LevelData* d = lm.get(i);
        MissionSession s(d);
        std::printf("==== Mission %d.%d  %s  (%s)\n", d->act, d->level, d->title.c_str(), d->topic.c_str());
        std::printf("Parameters: start=%s", s.graph()->label(d->start).c_str());
        if (d->kind == LevelData::K_DIJKSTRA || d->kind == LevelData::K_FLOW)
        {
            std::printf(", target=%s", s.graph()->label(d->target).c_str());
        }
        std::printf(", mode=%s\n", d->kindName().c_str());
        std::printf("Reference outcomes (from the levels file):");
        for (int k = 0; k < d->expectCount; k++)
        {
            std::printf(" [round %d] %s=%d", d->expectRound[k] + 1, d->expectName[k].c_str(), d->expectValue[k]);
        }
        std::printf("\n");
        std::printf("Input graph: %d vertices, %d edges\n", s.graph()->vertexCount(), s.graph()->edgeCount());
        for (int e = 0; e < s.graph()->edgeCount(); e++)
        {
            std::printf("  %s\n", s.graph()->edgeListLine(e).c_str());
        }
        playPerfect(s);
        std::printf("Execution record (%d lines):\n", s.logLines());
        for (int l = 0; l < s.logLines(); l++)
        {
            std::printf("  %s\n", s.logLine(l).c_str());
        }
        std::printf("Final answer:\n%s\n", s.referenceAnswer().c_str());
        std::printf("Verification: %s\n", s.hasWon() && s.failure().empty() ? "PASSED (independent check)" : "FAILED");
        std::printf("Score: %d moves, %d mistakes, heat %d/%d, %d stars\n\n", s.moves(), s.mistakes(), s.heat(), s.capacity(), s.stars());
    }
    return 0;
}
