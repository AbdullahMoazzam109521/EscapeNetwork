#include "StatePanel.h"

StatePanel::StatePanel()
{
    textSize = 13;
    lineHeight = 17;
}

void StatePanel::setTextSize(int size)
{
    textSize = size;
}

void StatePanel::setLineHeight(float height)
{
    lineHeight = height;
}

int StatePanel::draw(Ui& ui, const AlgoRunner* runner, float x, float y, float w, float h, const ThemeColors& theme) const
{
    ui.panel(x, y, w, h, theme);
    ui.text("Algorithm state", x + 12, y + 8, 16, theme.title, Ui::FONT_SERIF, Ui::ALIGN_LEFT);
    ui.line(x + 10, y + 34, x + w - 10, y + 34, 1, theme.panelEdge);
    if (runner == 0)
    {
        return 0;
    }
    float ty = y + 42;
    int count = runner->panelLines();
    for (int i = 0; i < count; i++)
    {
        std::string line = runner->panelLine(i);
        int lines = ui.countWrapLines(line, w - 24, textSize, Ui::FONT_REGULAR);
        if (lines < 1)
        {
            lines = 1;
        }
        if (ty + lines * lineHeight > y + h - 8)
        {
            ui.text("...", x + 12, ty, textSize, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
            return count - i;
        }
        bool header = (line.size() > 0 && line[line.size() - 1] == ':');
        ui.wrap(line, x + 12, ty, w - 24, textSize, header ? theme.title : theme.text, header ? Ui::FONT_BOLD : Ui::FONT_REGULAR, lineHeight);
        ty += lines * lineHeight + 2;
    }
    return 0;
}
