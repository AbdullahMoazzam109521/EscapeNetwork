#pragma once
#include <string>
#include "Graph.h"

// A step-by-step algorithm that the player can drive.
//
// Every algorithm in the game is a runner. A runner holds the whole algorithm state
// (queue, stack, distances, sets ...). The player makes the decisions (isLegal / apply);
// "Step" asks the runner for its own canonical move (canonical + apply); "Run" repeats
// that until the algorithm is done. A runner knows nothing about SFML or the screen:
// the interface only reads the colours, tags and panel lines.
class AlgoRunner
{
public:
    // visual state of a vertex or an edge (the GUI adds a second cue: outline, label ...)
    static const int VS_NEUTRAL = 0;     // unvisited / unused
    static const int VS_CURRENT = 1;     // current vertex or edge
    static const int VS_FRONTIER = 2;    // frontier / candidate
    static const int VS_DONE = 3;        // visited / processed
    static const int VS_ACCEPT = 4;      // accepted final path / MST edge
    static const int VS_REJECT = 5;      // rejected / invalid choice

    // kinds of player move
    static const int MOVE_NONE = 0;
    static const int MOVE_VERTEX = 1;    // click a vertex
    static const int MOVE_EDGE = 2;      // click an edge
    static const int MOVE_ACCEPT = 3;    // accept the current edge
    static const int MOVE_REJECT = 4;    // reject the current edge
    static const int MOVE_ANSWER = 5;    // press an answer button (see answerValue)

    // which inputs the interface should offer right now (bit mask)
    static const int MASK_VERTEX = 1;
    static const int MASK_EDGE = 2;
    static const int MASK_ACCEPT = 4;    // Accept and Reject buttons for currentEdge()
    static const int MASK_ANSWER = 8;    // answer buttons: answerCount() of them

protected:
    const Graph* graph;
    int vState[Graph::MAX_V];
    int eState[Graph::MAX_E];
    bool done;
    bool validInput;
    std::string note;
    int moveCount;

    void clearStates();
    std::string name(int v) const;

public:
    AlgoRunner(const Graph* g);
    virtual ~AlgoRunner();

    virtual std::string title() const = 0;
    virtual std::string prompt() const = 0;          // what the player must do now
    virtual void restart() = 0;
    virtual int inputMask() const = 0;
    virtual bool isLegal(int kind, int id) const = 0;
    virtual void apply(int kind, int id) = 0;        // only call when isLegal is true
    virtual void canonical(int& kind, int& id) const = 0;   // the correct next move
    virtual int panelLines() const = 0;
    virtual std::string panelLine(int i) const = 0;
    virtual std::string vertexTag(int v) const;      // small text next to a vertex ("" = none)
    virtual std::string edgeTag(int e) const;        // small text on an edge ("" = show weight)
    virtual int vertexGroup(int v) const;            // 0 or 1 for two-colour pictures, -1 = none
    virtual int currentEdge() const;                 // edge for Accept / Reject, -1 = none
    virtual int lastHeat() const;                    // heat added by the last move (route only)
    virtual int answerCount() const;
    virtual int answerValue(int i) const;
    virtual std::string answerLabel(int i) const;
    // Independent check of the final result (uses the Validator). report explains a failure.
    virtual bool verify(std::string& report) const = 0;
    virtual std::string resultText() const = 0;      // the reference answer in words

    bool isFinished() const;
    bool isInputValid() const;
    int vertexState(int v) const;
    int edgeState(int e) const;
    const std::string& lastNote() const;
    int moves() const;
    const Graph* getGraph() const;

    // Applies the move when it is legal. Returns false (and changes nothing) otherwise.
    bool play(int kind, int id);
    // Plays the canonical move. Returns false when finished.
    bool autoMove();
    // Plays canonical moves until finished (or maxMoves). Returns true when finished.
    bool runToEnd(int maxMoves);
};
