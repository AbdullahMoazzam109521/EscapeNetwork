#pragma once
#include "AlgoRunner.h"

// Question missions: the player reads the supplied graph in its three forms (adjacency list,
// adjacency matrix, edge list) and answers multiple-choice questions about it. A wrong
// answer is a mistake; the same question stays until it is answered correctly.
// The correct answers are computed by scanning the edge list directly.
class QuestionRunner : public AlgoRunner
{
public:
    static const int Q_OUT_DEGREE = 0;     // a = vertex
    static const int Q_IN_DEGREE = 1;      // a = vertex
    static const int Q_MATRIX = 2;         // a = row, b = column
    static const int Q_EDGE_COUNT = 3;
    static const int Q_COMPONENTS = 4;
    static const int Q_HAS_CYCLE = 5;      // undirected graph
    static const int Q_NEIGHBOURS = 6;     // a = vertex (undirected: how many neighbours)
    static const int MAX_QUESTIONS = 6;
    static const int MAX_OPTIONS = 4;

private:
    int kinds[MAX_QUESTIONS];
    int argA[MAX_QUESTIONS];
    int argB[MAX_QUESTIONS];
    int total;
    int current;
    bool showForms;
    int options[MAX_OPTIONS];
    int optionCount;
    int correct;

    int answerFor(int kind, int a, int b) const;
    bool yesNo(int kind) const;
    void prepareOptions();
    std::string questionText(int index) const;

public:
    QuestionRunner(const Graph* g, bool showAllForms);

    void addQuestion(int kind, int a, int b);

    std::string title() const;
    std::string prompt() const;
    void restart();
    int inputMask() const;
    bool isLegal(int kind, int id) const;
    void apply(int kind, int id);
    void canonical(int& kind, int& id) const;
    int panelLines() const;
    std::string panelLine(int i) const;
    int answerCount() const;
    int answerValue(int i) const;
    std::string answerLabel(int i) const;
    bool verify(std::string& report) const;
    std::string resultText() const;

    int questionCount() const;
    int questionNumber() const;
};
