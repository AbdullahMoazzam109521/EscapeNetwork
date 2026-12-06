#include "QuestionRunner.h"
#include "Validator.h"

QuestionRunner::QuestionRunner(const Graph* g, bool showAllForms)
    : AlgoRunner(g)
{
    total = 0;
    current = 0;
    showForms = showAllForms;
    optionCount = 0;
    correct = 0;
    restart();
}

void QuestionRunner::addQuestion(int kind, int a, int b)
{
    if (total >= MAX_QUESTIONS)
    {
        return;
    }
    kinds[total] = kind;
    argA[total] = a;
    argB[total] = b;
    total++;
    restart();
}

bool QuestionRunner::yesNo(int kind) const
{
    return kind == Q_HAS_CYCLE;
}

int QuestionRunner::answerFor(int kind, int a, int b) const
{
    int count = 0;
    if (kind == Q_OUT_DEGREE || kind == Q_NEIGHBOURS)
    {
        for (int e = 0; e < graph->edgeCount(); e++)
        {
            if (graph->edgeFrom(e) == a)
            {
                count++;
            }
            else if (!graph->edgeDirected(e) && graph->edgeTo(e) == a)
            {
                count++;
            }
        }
        return count;
    }
    if (kind == Q_IN_DEGREE)
    {
        for (int e = 0; e < graph->edgeCount(); e++)
        {
            if (graph->edgeTo(e) == a)
            {
                count++;
            }
            else if (!graph->edgeDirected(e) && graph->edgeFrom(e) == a)
            {
                count++;
            }
        }
        return count;
    }
    if (kind == Q_MATRIX)
    {
        for (int e = 0; e < graph->edgeCount(); e++)
        {
            bool forward = graph->edgeFrom(e) == a && graph->edgeTo(e) == b;
            bool backward = !graph->edgeDirected(e) && graph->edgeFrom(e) == b && graph->edgeTo(e) == a;
            if (forward || backward)
            {
                return 1;
            }
        }
        return 0;
    }
    if (kind == Q_EDGE_COUNT)
    {
        return graph->edgeCount();
    }
    int pieces = Validator::componentCount(*graph, -1, -1);
    if (kind == Q_COMPONENTS)
    {
        return pieces;
    }
    // a simple undirected graph has a cycle exactly when it has more edges than a forest
    if (graph->edgeCount() > graph->vertexCount() - pieces)
    {
        return 1;
    }
    return 0;
}

void QuestionRunner::prepareOptions()
{
    optionCount = 0;
    if (current >= total)
    {
        return;
    }
    int kind = kinds[current];
    correct = answerFor(kind, argA[current], argB[current]);
    if (yesNo(kind) || kind == Q_MATRIX)
    {
        options[0] = 0;
        options[1] = 1;
        optionCount = 2;
        return;
    }
    int candidates[7];
    candidates[0] = correct;
    candidates[1] = correct + 1;
    candidates[2] = correct - 1;
    candidates[3] = correct + 2;
    candidates[4] = correct - 2;
    candidates[5] = correct + 3;
    candidates[6] = correct + 4;
    for (int i = 0; i < 7 && optionCount < MAX_OPTIONS; i++)
    {
        if (candidates[i] >= 0)
        {
            options[optionCount] = candidates[i];
            optionCount++;
        }
    }
    for (int i = 1; i < optionCount; i++)
    {
        int value = options[i];
        int j = i - 1;
        while (j >= 0 && options[j] > value)
        {
            options[j + 1] = options[j];
            j--;
        }
        options[j + 1] = value;
    }
}

std::string QuestionRunner::questionText(int index) const
{
    int kind = kinds[index];
    int a = argA[index];
    int b = argB[index];
    if (kind == Q_OUT_DEGREE)
    {
        return "How many districts can you reach in ONE move from " + name(a) + "?";
    }
    if (kind == Q_NEIGHBOURS)
    {
        return "How many neighbouring districts does " + name(a) + " have?";
    }
    if (kind == Q_IN_DEGREE)
    {
        return "How many streets lead INTO " + name(a) + "?";
    }
    if (kind == Q_MATRIX)
    {
        return "In the adjacency matrix, what is the entry in row " + name(a) + ", column " + name(b) + "?";
    }
    if (kind == Q_EDGE_COUNT)
    {
        return "How many lines does the edge list have?";
    }
    if (kind == Q_COMPONENTS)
    {
        return "How many separate groups of connected districts are there?";
    }
    return "Is there a cycle (a loop of streets) in this map?";
}

std::string QuestionRunner::title() const
{
    return "Graph representations";
}

std::string QuestionRunner::prompt() const
{
    if (done)
    {
        return "All questions answered.";
    }
    return "Question " + std::to_string(current + 1) + " of " + std::to_string(total) + ": " + questionText(current);
}

void QuestionRunner::restart()
{
    clearStates();
    done = false;
    moveCount = 0;
    current = 0;
    note = "Read the graph in all its forms, then answer.";
    prepareOptions();
    if (total == 0)
    {
        done = true;
    }
}

int QuestionRunner::inputMask() const
{
    if (done)
    {
        return 0;
    }
    return MASK_ANSWER;
}

bool QuestionRunner::isLegal(int kind, int id) const
{
    if (done || kind != MOVE_ANSWER)
    {
        return false;
    }
    return id == correct;
}

void QuestionRunner::apply(int kind, int id)
{
    note = "Correct: " + questionText(current);
    current++;
    if (current >= total)
    {
        done = true;
        optionCount = 0;
        note += "  All answers match the graph.";
        return;
    }
    prepareOptions();
}

void QuestionRunner::canonical(int& kind, int& id) const
{
    kind = MOVE_NONE;
    id = 0;
    if (done)
    {
        return;
    }
    kind = MOVE_ANSWER;
    id = correct;
}

int QuestionRunner::panelLines() const
{
    if (!showForms)
    {
        return 3;
    }
    int n = graph->vertexCount();
    return 1 + n + 2 + n + 1 + graph->edgeCount();
}

std::string QuestionRunner::panelLine(int i) const
{
    int n = graph->vertexCount();
    if (!showForms)
    {
        if (i == 0)
        {
            return "Questions answered: " + std::to_string(current) + " of " + std::to_string(total);
        }
        if (i == 1)
        {
            return "Vertices: " + std::to_string(n) + "   Edges: " + std::to_string(graph->edgeCount());
        }
        return "Use the picture and the list below it.";
    }
    int k = i;
    if (k == 0)
    {
        return "ADJACENCY LIST";
    }
    k--;
    if (k < n)
    {
        return graph->adjacencyListLine(k);
    }
    k -= n;
    if (k == 0)
    {
        return "ADJACENCY MATRIX (row = from, column = to)";
    }
    if (k == 1)
    {
        return graph->matrixHeader();
    }
    k -= 2;
    if (k < n)
    {
        return graph->matrixRow(k);
    }
    k -= n;
    if (k == 0)
    {
        return "EDGE LIST";
    }
    k--;
    return graph->edgeListLine(k);
}

int QuestionRunner::answerCount() const
{
    return optionCount;
}

int QuestionRunner::answerValue(int i) const
{
    return options[i];
}

std::string QuestionRunner::answerLabel(int i) const
{
    if (current < total && yesNo(kinds[current]))
    {
        return options[i] == 1 ? "Yes" : "No";
    }
    return std::to_string(options[i]);
}

bool QuestionRunner::verify(std::string& report) const
{
    if (!done)
    {
        report = "Not every question is answered.";
        return false;
    }
    report = "All " + std::to_string(total) + " answers equal the values computed from the edge list.";
    return true;
}

std::string QuestionRunner::resultText() const
{
    std::string text;
    for (int i = 0; i < total; i++)
    {
        int value = answerFor(kinds[i], argA[i], argB[i]);
        text += std::to_string(i + 1) + ") " + questionText(i) + " = " + std::to_string(value);
        if (i + 1 < total)
        {
            text += "   ";
        }
    }
    return text;
}

int QuestionRunner::questionCount() const
{
    return total;
}

int QuestionRunner::questionNumber() const
{
    return current;
}
