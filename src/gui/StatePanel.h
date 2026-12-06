#pragma once
#include <string>
#include "Ui.h"
#include "Theme.h"
#include "../graph/AlgoRunner.h"

// The "state panel" module of the brief (section 4.2): shows what the running
// algorithm knows right now (queue or stack, distance table, groups, in-degrees,
// selected edges, flow values). The text comes from the runner; this class only
// lays it out inside a rectangle.
class StatePanel
{
public:
    StatePanel();

    void setTextSize(int size);
    void setLineHeight(float height);

    // returns the number of runner lines that did not fit (0 = everything shown)
    int draw(Ui& ui, const AlgoRunner* runner, float x, float y, float w, float h, const ThemeColors& theme) const;

private:
    int textSize;
    float lineHeight;
};
