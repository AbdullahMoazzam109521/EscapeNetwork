#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "Ui.h"
#include "Theme.h"
#include "../graph/Graph.h"
#include "../graph/AlgoRunner.h"

// Draws a graph on the canvas: vertices, edges, labels and the highlights of the current
// algorithm state. Colour is never the only cue: every state also has a shape, an outline
// or a line style (see drawLegend).
//   neutral  grey, thin line          current   gold + double ring / thick glowing line
//   frontier blue + dashed ring/line  visited   teal + small dot
//   accepted green + check mark       rejected  red + cross, dashed line
class Renderer
{
public:
    static const int NODE_R = 22;

private:
    Ui* ui;

    static sf::Color stateColor(int state);
    void dashedLine(float x1, float y1, float x2, float y2, float thickness, sf::Color color);
    void checkMark(float x, float y, float size, sf::Color color);
    void crossMark(float x, float y, float size, sf::Color color);
    void arrowHead(float x, float y, float dx, float dy, sf::Color color);
    void labelBox(const std::string& text, float x, float y, sf::Color textColor);
    void drawEdge(const Graph& g, int e, const AlgoRunner* runner, float ox, float oy, bool hover, bool hinted, float time);
    void drawVertex(const Graph& g, int v, const AlgoRunner* runner, float ox, float oy, const ThemeColors& theme, bool hover, bool hinted, float time);

public:
    Renderer(Ui& drawing);

    void draw(const Graph& g, const AlgoRunner* runner, float ox, float oy, const ThemeColors& theme,
              int hoverVertex, int hoverEdge, int hintKind, int hintId, float time);
    // the vertex under the mouse (or -1) and the edge under the mouse (or -1)
    int vertexAt(const Graph& g, float ox, float oy, float mx, float my) const;
    int edgeAt(const Graph& g, float ox, float oy, float mx, float my) const;
    void drawLegend(float x, float y, const ThemeColors& theme);
    // the same six states in one row (used under the level screen)
    void drawLegendStrip(float x, float y, float width);
};
