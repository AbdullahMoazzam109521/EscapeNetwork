#include "LevelManager.h"
#include "../graph/Validator.h"
#include <cstdio>
#include <cstdlib>
#include "SaveManager.h"

LevelManager::LevelManager()
{
    loadedCount = 0;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        loaded[i] = false;
        bestStars[i] = 0;
    }
}

std::string LevelManager::trim(const std::string& text)
{
    int a = 0;
    int b = (int)text.size();
    while (a < b && (text[a] == ' ' || text[a] == '\t' || text[a] == '\r' || text[a] == '\n'))
    {
        a++;
    }
    while (b > a && (text[b - 1] == ' ' || text[b - 1] == '\t' || text[b - 1] == '\r' || text[b - 1] == '\n'))
    {
        b--;
    }
    return text.substr(a, b - a);
}

int LevelManager::splitWords(const std::string& line, std::string* words, int maxWords)
{
    int count = 0;
    int i = 0;
    int n = (int)line.size();
    while (i < n && count < maxWords)
    {
        while (i < n && (line[i] == ' ' || line[i] == '\t'))
        {
            i++;
        }
        if (i >= n)
        {
            break;
        }
        int start = i;
        while (i < n && line[i] != ' ' && line[i] != '\t')
        {
            i++;
        }
        words[count] = line.substr(start, i - start);
        count++;
    }
    return count;
}

std::string LevelManager::restAfterFirstWord(const std::string& line)
{
    int i = 0;
    int n = (int)line.size();
    while (i < n && line[i] != ' ' && line[i] != '\t')
    {
        i++;
    }
    return trim(line.substr(i));
}

bool LevelManager::fail(int lineNumber, const std::string& message)
{
    errorText = "levels file, line " + std::to_string(lineNumber) + ": " + message;
    return false;
}

const std::string& LevelManager::getError() const
{
    return errorText;
}

int LevelManager::indexOf(int act, int level)
{
    if (act < 1 || act > ACT_COUNT || level < 1 || level > LEVELS_PER_ACT)
    {
        return -1;
    }
    return (act - 1) * LEVELS_PER_ACT + (level - 1);
}

std::string LevelManager::actName(int act)
{
    if (act == 1)
    {
        return "Act 1 - Map of the City";
    }
    if (act == 2)
    {
        return "Act 2 - Escape Routes";
    }
    if (act == 3)
    {
        return "Act 3 - Underground Network";
    }
    if (act == 4)
    {
        return "Act 4 - Heist Planning";
    }
    return "Act 5 - Critical Links";
}

bool LevelManager::checkLevel(const LevelData& data, int index)
{
    std::string where = "level " + std::to_string(data.act) + "." + std::to_string(data.level) + ": ";
    if (data.roundCount < 1)
    {
        errorText = where + "no graph";
        return false;
    }
    int needRounds = 1;
    if (data.kind == LevelData::K_BELLMAN || data.kind == LevelData::K_TOPO || data.kind == LevelData::K_BIPARTITE)
    {
        needRounds = 2;
    }
    if (data.roundCount != needRounds)
    {
        errorText = where + "this kind of mission needs " + std::to_string(needRounds) + " round(s)";
        return false;
    }
    for (int r = 0; r < data.roundCount; r++)
    {
        const Graph& g = data.graphs[r];
        if (g.vertexCount() < 2 || g.edgeCount() < 1)
        {
            errorText = where + "a graph is too small";
            return false;
        }
        if (data.start < 0 || data.start >= g.vertexCount())
        {
            errorText = where + "start is not a vertex";
            return false;
        }
        bool usesTarget = (data.kind == LevelData::K_DIJKSTRA || data.kind == LevelData::K_FLOW);
        if (usesTarget && (data.target < 0 || data.target >= g.vertexCount() || data.target == data.start))
        {
            errorText = where + "target is not a vertex (or equals the start)";
            return false;
        }
        if (data.kind == LevelData::K_DIJKSTRA && g.hasNegativeWeight())
        {
            errorText = where + "Dijkstra needs non-negative weights";
            return false;
        }
        if (data.kind == LevelData::K_FLOW && !g.isDirected())
        {
            errorText = where + "a flow network must be directed";
            return false;
        }
    }
    if ((data.kind == LevelData::K_QUESTIONS || data.kind == LevelData::K_TRAVERSAL) && data.questionCount < 1)
    {
        errorText = where + "no questions";
        return false;
    }
    if (!checkReference(data, where))
    {
        return false;
    }
    (void)index;
    return true;
}

// Compares the predefined EXPECT values with answers recomputed by the Validator oracles
// (Floyd-Warshall, brute force over subsets, remove-and-recount). The file and the oracles
// must agree, otherwise the level is rejected at load time.
bool LevelManager::expectEqual(const LevelData& data, int round, const std::string& name, int actual, const std::string& where)
{
    if (!data.hasExpect(round, name))
    {
        errorText = where + "missing EXPECT " + std::to_string(round) + " " + name;
        return false;
    }
    if (data.expected(round, name) != actual)
    {
        errorText = where + "EXPECT " + name + " is " + std::to_string(data.expected(round, name)) + " but the oracle says " + std::to_string(actual);
        return false;
    }
    return true;
}

bool LevelManager::checkReference(const LevelData& data, const std::string& where)
{
    const Graph& g0 = data.graphs[0];
    if (data.kind == LevelData::K_QUESTIONS || data.kind == LevelData::K_TRAVERSAL)
    {
        for (int q = 0; q < data.questionCount; q++)
        {
            int a = data.questionA[q];
            int b = data.questionB[q];
            int answer = 0;
            int k = data.questionKind[q];
            if (k == 0)
            {
                answer = g0.outDegree(a);
            }
            else if (k == 1)
            {
                answer = g0.inDegree(a);
            }
            else if (k == 2)
            {
                answer = g0.matrixEntry(a, b);
            }
            else if (k == 3)
            {
                answer = g0.edgeCount();
            }
            else if (k == 4)
            {
                answer = Validator::componentCount(g0, -1, -1);
            }
            else
            {
                if (g0.isDirected())
                {
                    answer = Validator::hasDirectedCycle(g0) ? 1 : 0;
                }
                else
                {
                    answer = (g0.edgeCount() - g0.vertexCount() + Validator::componentCount(g0, -1, -1)) > 0 ? 1 : 0;
                }
            }
            if (!expectEqual(data, 0, "q" + std::to_string(q), answer, where))
            {
                return false;
            }
        }
        return true;
    }
    if (data.kind == LevelData::K_DIJKSTRA)
    {
        int dist[Graph::MAX_V];
        Validator::floydDistances(g0, data.start, dist);
        return expectEqual(data, 0, "cost", dist[data.target], where);
    }
    if (data.kind == LevelData::K_BELLMAN)
    {
        for (int r = 0; r < data.roundCount; r++)
        {
            int dist[Graph::MAX_V];
            bool negative = Validator::floydDistances(data.graphs[r], data.start, dist);
            if (!expectEqual(data, r, "negcycle", negative ? 1 : 0, where))
            {
                return false;
            }
            if (!negative && !expectEqual(data, r, "dist" + std::to_string(data.target), dist[data.target], where))
            {
                return false;
            }
        }
        return true;
    }
    if (data.kind == LevelData::K_KRUSKAL || data.kind == LevelData::K_PRIM)
    {
        return expectEqual(data, 0, "weight", Validator::bruteForceMstWeight(g0), where);
    }
    if (data.kind == LevelData::K_TOPO)
    {
        for (int r = 0; r < data.roundCount; r++)
        {
            if (!expectEqual(data, r, "dag", Validator::hasDirectedCycle(data.graphs[r]) ? 0 : 1, where))
            {
                return false;
            }
        }
        return true;
    }
    if (data.kind == LevelData::K_BIPARTITE)
    {
        for (int r = 0; r < data.roundCount; r++)
        {
            if (!expectEqual(data, r, "bipartite", Validator::isBipartiteOracle(data.graphs[r]) ? 1 : 0, where))
            {
                return false;
            }
        }
        return true;
    }
    if (data.kind == LevelData::K_CUTS)
    {
        int bridges = 0;
        for (int e = 0; e < g0.edgeCount(); e++)
        {
            if (Validator::isBridgeEdge(g0, e))
            {
                bridges++;
            }
        }
        int cuts = 0;
        for (int v = 0; v < g0.vertexCount(); v++)
        {
            if (Validator::isCutVertex(g0, v))
            {
                cuts++;
            }
        }
        return expectEqual(data, 0, "bridges", bridges, where) && expectEqual(data, 0, "cutvertices", cuts, where);
    }
    return expectEqual(data, 0, "flow", Validator::bruteForceMinCut(g0, data.start, data.target), where);
}

bool LevelManager::load(const std::string& path)
{
    errorText = "";
    loadedCount = 0;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        loaded[i] = false;
    }
    FILE* file = fopen(path.c_str(), "rb");
    if (file == 0)
    {
        errorText = "cannot open " + path;
        return false;
    }
    std::string text;
    char buffer[1024];
    size_t got = 0;
    while ((got = fread(buffer, 1, sizeof(buffer), file)) > 0)
    {
        text.append(buffer, got);
    }
    fclose(file);

    LevelData current;
    bool inLevel = false;
    bool inRound = false;
    int lineNumber = 0;
    int pos = 0;
    int total = (int)text.size();
    while (pos < total)
    {
        int end = pos;
        while (end < total && text[end] != '\n')
        {
            end++;
        }
        std::string line = trim(text.substr(pos, end - pos));
        pos = end + 1;
        lineNumber++;
        if (line.empty() || line[0] == '#')
        {
            continue;
        }
        std::string words[8];
        int count = splitWords(line, words, 8);
        const std::string& key = words[0];

        if (key == "LEVEL")
        {
            if (inLevel || count < 3)
            {
                return fail(lineNumber, "LEVEL needs an act and a level number");
            }
            current = LevelData();
            current.act = std::atoi(words[1].c_str());
            current.level = std::atoi(words[2].c_str());
            inLevel = true;
            inRound = false;
        }
        else if (!inLevel)
        {
            return fail(lineNumber, "text outside a LEVEL block");
        }
        else if (key == "TITLE")
        {
            current.title = restAfterFirstWord(line);
        }
        else if (key == "CONCEPT")
        {
            current.topic = restAfterFirstWord(line);
        }
        else if (key == "MISSION")
        {
            current.mission = restAfterFirstWord(line);
        }
        else if (key == "HINT")
        {
            current.hint = restAfterFirstWord(line);
        }
        else if (key == "EXPLAIN")
        {
            current.explanation = restAfterFirstWord(line);
        }
        else if (key == "KIND")
        {
            std::string name = count > 1 ? words[1] : "";
            int kind = -1;
            const char* names[10] = { "questions", "traversal", "dijkstra", "bellman", "kruskal", "prim", "topo", "bipartite", "cuts", "flow" };
            for (int k = 0; k < 10; k++)
            {
                if (name == names[k])
                {
                    kind = k;
                }
            }
            if (kind < 0)
            {
                return fail(lineNumber, "unknown KIND " + name);
            }
            current.kind = kind;
        }
        else if (key == "START")
        {
            current.start = count > 1 ? std::atoi(words[1].c_str()) : 0;
        }
        else if (key == "TARGET")
        {
            current.target = count > 1 ? std::atoi(words[1].c_str()) : 0;
        }
        else if (key == "ROUND")
        {
            if (inRound || current.roundCount >= LevelData::MAX_ROUNDS)
            {
                return fail(lineNumber, "too many rounds");
            }
            inRound = true;
            current.graphs[current.roundCount].clear();
        }
        else if (key == "V")
        {
            if (!inRound || count < 4)
            {
                return fail(lineNumber, "V needs: label x y inside a ROUND");
            }
            int id = current.graphs[current.roundCount].addVertex(words[1], std::atoi(words[2].c_str()), std::atoi(words[3].c_str()));
            if (id < 0)
            {
                return fail(lineNumber, "too many vertices");
            }
        }
        else if (key == "E")
        {
            if (!inRound || count < 6)
            {
                return fail(lineNumber, "E needs: from to weight capacity d|u inside a ROUND");
            }
            int id = current.graphs[current.roundCount].addEdge(std::atoi(words[1].c_str()), std::atoi(words[2].c_str()),
                                                                std::atoi(words[3].c_str()), std::atoi(words[4].c_str()), words[5] == "d");
            if (id < 0)
            {
                return fail(lineNumber, "bad edge (ends, self loop or too many edges)");
            }
        }
        else if (key == "ENDROUND")
        {
            if (!inRound)
            {
                return fail(lineNumber, "ENDROUND without ROUND");
            }
            current.graphs[current.roundCount].finish();
            current.roundCount++;
            inRound = false;
        }
        else if (key == "Q")
        {
            if (count < 4 || current.questionCount >= LevelData::MAX_QUESTIONS)
            {
                return fail(lineNumber, "bad question");
            }
            int q = current.questionCount;
            current.questionKind[q] = std::atoi(words[1].c_str());
            current.questionA[q] = std::atoi(words[2].c_str());
            current.questionB[q] = std::atoi(words[3].c_str());
            current.questionCount++;
        }
        else if (key == "EXPECT")
        {
            if (count < 4 || !current.addExpect(std::atoi(words[1].c_str()), words[2], std::atoi(words[3].c_str())))
            {
                return fail(lineNumber, "EXPECT needs: round name value (and at most 12 per level)");
            }
        }
        else if (key == "ENDLEVEL")
        {
            if (inRound)
            {
                return fail(lineNumber, "ROUND not closed");
            }
            int index = indexOf(current.act, current.level);
            if (index < 0)
            {
                return fail(lineNumber, "act or level number out of range");
            }
            if (loaded[index])
            {
                return fail(lineNumber, "level defined twice");
            }
            if (!checkLevel(current, index))
            {
                return false;
            }
            levels[index] = current;
            loaded[index] = true;
            loadedCount++;
            inLevel = false;
        }
        else
        {
            return fail(lineNumber, "unknown word " + key);
        }
    }
    if (inLevel)
    {
        errorText = "levels file ends inside a LEVEL block";
        return false;
    }
    if (loadedCount != LEVEL_COUNT)
    {
        errorText = "expected " + std::to_string(LEVEL_COUNT) + " levels, found " + std::to_string(loadedCount);
        return false;
    }
    return true;
}

int LevelManager::levelCount() const
{
    return loadedCount;
}

const LevelData* LevelManager::get(int index) const
{
    if (index < 0 || index >= LEVEL_COUNT || !loaded[index])
    {
        return 0;
    }
    return &levels[index];
}

int LevelManager::getStars(int index) const
{
    if (index < 0 || index >= LEVEL_COUNT)
    {
        return 0;
    }
    return bestStars[index];
}

bool LevelManager::recordResult(int index, int stars)
{
    if (index < 0 || index >= LEVEL_COUNT || stars < 0 || stars > 3)
    {
        return false;
    }
    if (stars > bestStars[index])
    {
        bestStars[index] = stars;
        return true;
    }
    return false;
}

int LevelManager::totalStars() const
{
    int total = 0;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        total += bestStars[i];
    }
    return total;
}

int LevelManager::clearedCount() const
{
    int count = 0;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        if (bestStars[i] > 0)
        {
            count++;
        }
    }
    return count;
}

bool LevelManager::isCleared(int index) const
{
    return getStars(index) > 0;
}

void LevelManager::resetProgress()
{
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        bestStars[i] = 0;
    }
}

bool LevelManager::saveProgress(const std::string& path) const
{
    return SaveManager::save(path, bestStars, LEVEL_COUNT);
}

bool LevelManager::loadProgress(const std::string& path)
{
    int values[LEVEL_COUNT];
    if (!SaveManager::load(path, values, LEVEL_COUNT))
    {
        return false;
    }
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        bestStars[i] = values[i];
    }
    return true;
}
