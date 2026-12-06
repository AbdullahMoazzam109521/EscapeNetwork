#include "Renderer.h"
#include <cmath>

Renderer::Renderer(Ui& drawing)
{
    ui = &drawing;
}

sf::Color Renderer::stateColor(int state)
{
    if (state == AlgoRunner::VS_CURRENT)
    {
        return sf::Color(255, 205, 60);
    }
    if (state == AlgoRunner::VS_FRONTIER)
    {
        return sf::Color(70, 140, 255);
    }
    if (state == AlgoRunner::VS_DONE)
    {
        return sf::Color(50, 160, 165);
    }
    if (state == AlgoRunner::VS_ACCEPT)
    {
        return sf::Color(70, 200, 110);
    }
    if (state == AlgoRunner::VS_REJECT)
    {
        return sf::Color(235, 80, 70);
    }
    return sf::Color(135, 138, 150);
}

void Renderer::dashedLine(float x1, float y1, float x2, float y2, float thickness, sf::Color color)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1)
    {
        return;
    }
    float ux = dx / length;
    float uy = dy / length;
    float pos = 0;
    while (pos < length)
    {
        float end = pos + 9;
        if (end > length)
        {
            end = length;
        }
        ui->line(x1 + ux * pos, y1 + uy * pos, x1 + ux * end, y1 + uy * end, thickness, color);
        pos += 15;
    }
}

void Renderer::checkMark(float x, float y, float size, sf::Color color)
{
    ui->line(x - size, y, x - size * 0.3f, y + size * 0.7f, 3, color);
    ui->line(x - size * 0.3f, y + size * 0.7f, x + size, y - size * 0.7f, 3, color);
}

void Renderer::crossMark(float x, float y, float size, sf::Color color)
{
    ui->line(x - size, y - size, x + size, y + size, 3, color);
    ui->line(x - size, y + size, x + size, y - size, 3, color);
}

void Renderer::arrowHead(float x, float y, float dx, float dy, sf::Color color)
{
    float angle = std::atan2(dy, dx) * 180.f / 3.14159265f;
    ui->polygon(x, y, 9, 3, angle + 90.f, color, sf::Color::Transparent, 0);
}

void Renderer::labelBox(const std::string& text, float x, float y, sf::Color textColor)
{
    float w = ui->textWidth(text, 14, Ui::FONT_BOLD) + 10;
    ui->roundRect(x - w / 2, y - 10, w, 20, 5, sf::Color(14, 16, 28, 235), sf::Color(110, 112, 130), 1);
    ui->text(text, x, y - 9, 14, textColor, Ui::FONT_BOLD, Ui::ALIGN_CENTER);
}

void Renderer::drawEdge(const Graph& g, int e, const AlgoRunner* runner, float ox, float oy, bool hover, bool hinted, float time)
{
    int a = g.edgeFrom(e);
    int b = g.edgeTo(e);
    float x1 = ox + (float)g.x(a);
    float y1 = oy + (float)g.y(a);
    float x2 = ox + (float)g.x(b);
    float y2 = oy + (float)g.y(b);
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1)
    {
        return;
    }
    float ux = dx / length;
    float uy = dy / length;
    int state = (runner != 0) ? runner->edgeState(e) : AlgoRunner::VS_NEUTRAL;
    sf::Color color = stateColor(state);
    float thick = 2;
    if (state == AlgoRunner::VS_CURRENT || state == AlgoRunner::VS_ACCEPT)
    {
        thick = 5;
    }
    else if (state != AlgoRunner::VS_NEUTRAL)
    {
        thick = 3;
    }
    float sx = x1 + ux * (NODE_R + 2);
    float sy = y1 + uy * (NODE_R + 2);
    float ex = x2 - ux * (NODE_R + 2);
    float ey = y2 - uy * (NODE_R + 2);
    if (state == AlgoRunner::VS_CURRENT)
    {
        ui->line(sx, sy, ex, ey, 11, sf::Color(255, 205, 60, 70));
    }
    if (hinted)
    {
        float pulse = 0.5f + 0.5f * std::sin(time * 8.f);
        ui->line(sx, sy, ex, ey, 12, sf::Color(255, 255, 255, (sf::Uint8)(40 + 90 * pulse)));
    }
    if (hover)
    {
        ui->line(sx, sy, ex, ey, thick + 6, sf::Color(255, 255, 255, 60));
    }
    if (state == AlgoRunner::VS_FRONTIER || state == AlgoRunner::VS_REJECT)
    {
        dashedLine(sx, sy, ex, ey, thick, color);
    }
    else
    {
        ui->line(sx, sy, ex, ey, thick, color);
    }
    if (g.edgeDirected(e))
    {
        arrowHead(ex - ux * 4, ey - uy * 4, ux, uy, color);
    }
    // label: the runner may replace the weight (for example flow / capacity)
    std::string text;
    if (runner != 0)
    {
        text = runner->edgeTag(e);
    }
    if (text.empty())
    {
        text = std::to_string(g.edgeWeight(e));
    }
    float mx = (x1 + x2) / 2;
    float my = (y1 + y2) / 2;
    // push the label a little to the side so it does not sit on the line
    float nx = -uy * 13;
    float ny = ux * 13;
    sf::Color labelColor = (state == AlgoRunner::VS_NEUTRAL) ? sf::Color(235, 235, 240) : color;
    labelBox(text, mx + nx, my + ny, labelColor);
    if (state == AlgoRunner::VS_ACCEPT)
    {
        checkMark(mx - nx * 0.9f, my - ny * 0.9f, 6, color);
    }
    else if (state == AlgoRunner::VS_REJECT)
    {
        crossMark(mx - nx * 0.9f, my - ny * 0.9f, 6, color);
    }
}

void Renderer::drawVertex(const Graph& g, int v, const AlgoRunner* runner, float ox, float oy, const ThemeColors& theme, bool hover, bool hinted, float time)
{
    float x = ox + (float)g.x(v);
    float y = oy + (float)g.y(v);
    int state = (runner != 0) ? runner->vertexState(v) : AlgoRunner::VS_NEUTRAL;
    int group = (runner != 0) ? runner->vertexGroup(v) : -1;
    sf::Color color = stateColor(state);
    sf::Color fill = color;
    sf::Color textColor = sf::Color(20, 20, 30);
    if (state == AlgoRunner::VS_NEUTRAL)
    {
        fill = sf::Color(70, 74, 92);
        textColor = sf::Color(240, 240, 245);
    }
    if (state == AlgoRunner::VS_DONE || state == AlgoRunner::VS_FRONTIER || state == AlgoRunner::VS_REJECT)
    {
        textColor = sf::Color(250, 250, 255);
    }
    if (hinted)
    {
        float pulse = 0.5f + 0.5f * std::sin(time * 8.f);
        ui->circle(x, y, NODE_R + 12, sf::Color(255, 255, 255, (sf::Uint8)(30 + 80 * pulse)), sf::Color::Transparent, 0);
    }
    if (hover)
    {
        ui->circle(x, y, NODE_R + 8, sf::Color(255, 255, 255, 55), sf::Color::Transparent, 0);
    }
    if (state == AlgoRunner::VS_CURRENT)
    {
        ui->circle(x, y, NODE_R + 7, sf::Color::Transparent, sf::Color(255, 205, 60), 3);
    }
    if (state == AlgoRunner::VS_FRONTIER)
    {
        for (int i = 0; i < 12; i++)
        {
            float angle = (float)i * 3.14159265f / 6.f;
            ui->circle(x + (NODE_R + 7) * std::cos(angle), y + (NODE_R + 7) * std::sin(angle), 2.2f, color, sf::Color::Transparent, 0);
        }
    }
    sf::Color edge = sf::Color(235, 235, 240);
    if (group == 0)
    {
        fill = sf::Color(235, 150, 40);
        textColor = sf::Color(20, 20, 30);
        ui->circle(x, y, NODE_R, fill, edge, 3);
    }
    else if (group == 1)
    {
        fill = sf::Color(150, 90, 220);
        textColor = sf::Color(250, 250, 255);
        ui->polygon(x, y, NODE_R * 1.3f, 4, 45.f, fill, edge, 3);
    }
    else
    {
        ui->circle(x, y, NODE_R, fill, edge, state == AlgoRunner::VS_NEUTRAL ? 2.f : 3.f);
    }
    ui->text(g.label(v), x, y - 11, 20, textColor, Ui::FONT_BOLD, Ui::ALIGN_CENTER);
    if (state == AlgoRunner::VS_DONE)
    {
        ui->circle(x + 16, y - 16, 5, sf::Color(250, 250, 255), color, 2);
    }
    else if (state == AlgoRunner::VS_ACCEPT)
    {
        ui->circle(x + 17, y - 17, 10, sf::Color(20, 30, 24), color, 2);
        checkMark(x + 17, y - 17, 5, color);
    }
    else if (state == AlgoRunner::VS_REJECT)
    {
        ui->circle(x + 17, y - 17, 10, sf::Color(30, 20, 20), color, 2);
        crossMark(x + 17, y - 17, 4, color);
    }
    std::string tag;
    if (runner != 0)
    {
        tag = runner->vertexTag(v);
    }
    if (!tag.empty())
    {
        labelBox(tag, x, y + NODE_R + 17, sf::Color(255, 226, 150));
    }
    (void)theme;
}

void Renderer::draw(const Graph& g, const AlgoRunner* runner, float ox, float oy, const ThemeColors& theme,
                    int hoverVertex, int hoverEdge, int hintKind, int hintId, float time)
{
    for (int e = 0; e < g.edgeCount(); e++)
    {
        bool hinted = (hintKind == AlgoRunner::MOVE_EDGE && hintId == e);
        drawEdge(g, e, runner, ox, oy, e == hoverEdge, hinted, time);
    }
    for (int v = 0; v < g.vertexCount(); v++)
    {
        bool hinted = (hintKind == AlgoRunner::MOVE_VERTEX && hintId == v);
        drawVertex(g, v, runner, ox, oy, theme, v == hoverVertex, hinted, time);
    }
}

int Renderer::vertexAt(const Graph& g, float ox, float oy, float mx, float my) const
{
    int best = -1;
    float bestDistance = (float)NODE_R + 8;
    for (int v = 0; v < g.vertexCount(); v++)
    {
        float dx = mx - (ox + (float)g.x(v));
        float dy = my - (oy + (float)g.y(v));
        float d = std::sqrt(dx * dx + dy * dy);
        if (d <= bestDistance)
        {
            bestDistance = d;
            best = v;
        }
    }
    return best;
}

int Renderer::edgeAt(const Graph& g, float ox, float oy, float mx, float my) const
{
    int best = -1;
    float bestDistance = 11;
    for (int e = 0; e < g.edgeCount(); e++)
    {
        float x1 = ox + (float)g.x(g.edgeFrom(e));
        float y1 = oy + (float)g.y(g.edgeFrom(e));
        float x2 = ox + (float)g.x(g.edgeTo(e));
        float y2 = oy + (float)g.y(g.edgeTo(e));
        float dx = x2 - x1;
        float dy = y2 - y1;
        float len2 = dx * dx + dy * dy;
        if (len2 < 1)
        {
            continue;
        }
        float t = ((mx - x1) * dx + (my - y1) * dy) / len2;
        if (t < 0)
        {
            t = 0;
        }
        if (t > 1)
        {
            t = 1;
        }
        float px = x1 + t * dx - mx;
        float py = y1 + t * dy - my;
        float d = std::sqrt(px * px + py * py);
        if (d < bestDistance)
        {
            bestDistance = d;
            best = e;
        }
    }
    return best;
}

void Renderer::drawLegend(float x, float y, const ThemeColors& theme)
{
    ui->text("Legend", x, y, 14, theme.title, Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    float cy = y + 34;
    // neutral
    ui->circle(x + 14, cy, 9, sf::Color(70, 74, 92), sf::Color(235, 235, 240), 2);
    ui->text("Unvisited / unused (grey)", x + 34, cy - 9, 13, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cy += 26;
    ui->circle(x + 14, cy, 9, sf::Color(255, 205, 60), sf::Color(235, 235, 240), 2);
    ui->circle(x + 14, cy, 14, sf::Color::Transparent, sf::Color(255, 205, 60), 2);
    ui->text("Current (gold, double ring)", x + 34, cy - 9, 13, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cy += 28;
    ui->circle(x + 14, cy, 9, sf::Color(70, 140, 255), sf::Color(235, 235, 240), 2);
    for (int i = 0; i < 10; i++)
    {
        float angle = (float)i * 3.14159265f / 5.f;
        ui->circle(x + 14 + 14 * std::cos(angle), cy + 14 * std::sin(angle), 1.6f, sf::Color(70, 140, 255), sf::Color::Transparent, 0);
    }
    ui->text("Frontier (blue, dotted ring)", x + 34, cy - 9, 13, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cy += 28;
    ui->circle(x + 14, cy, 9, sf::Color(50, 160, 165), sf::Color(235, 235, 240), 2);
    ui->circle(x + 22, cy - 8, 3.5f, sf::Color(250, 250, 255), sf::Color(50, 160, 165), 1);
    ui->text("Visited (teal, small dot)", x + 34, cy - 9, 13, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cy += 26;
    ui->circle(x + 14, cy, 9, sf::Color(70, 200, 110), sf::Color(235, 235, 240), 2);
    checkMark(x + 14, cy, 4, sf::Color(20, 30, 24));
    ui->text("Accepted (green, check)", x + 34, cy - 9, 13, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cy += 26;
    ui->circle(x + 14, cy, 9, sf::Color(235, 80, 70), sf::Color(235, 235, 240), 2);
    crossMark(x + 14, cy, 3.5f, sf::Color(250, 250, 255));
    ui->text("Rejected (red, cross)", x + 34, cy - 9, 13, theme.text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
}

void Renderer::drawLegendStrip(float x, float y, float width)
{
    float step = width / 6.f;
    float cy = y + 11;
    float cx = x + 14;
    sf::Color grey(70, 74, 92);
    sf::Color rim(235, 235, 240);
    sf::Color text(225, 225, 232);

    ui->circle(cx, cy, 7, grey, rim, 2);
    ui->text("Unvisited (grey)", cx + 14, y + 3, 12, text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cx += step;
    ui->circle(cx, cy, 6, sf::Color(255, 205, 60), rim, 2);
    ui->circle(cx, cy, 10, sf::Color::Transparent, sf::Color(255, 205, 60), 2);
    ui->text("Current (gold, ring)", cx + 15, y + 3, 12, text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cx += step;
    ui->circle(cx, cy, 6, sf::Color(70, 140, 255), rim, 2);
    for (int i = 0; i < 8; i++)
    {
        float angle = (float)i * 3.14159265f / 4.f;
        ui->circle(cx + 10 * std::cos(angle), cy + 10 * std::sin(angle), 1.4f, sf::Color(70, 140, 255), sf::Color::Transparent, 0);
    }
    ui->text("Frontier (blue, dotted)", cx + 15, y + 3, 12, text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cx += step;
    ui->circle(cx, cy, 7, sf::Color(50, 160, 165), rim, 2);
    ui->circle(cx + 6, cy - 6, 2.6f, sf::Color(250, 250, 255), sf::Color(50, 160, 165), 1);
    ui->text("Visited (teal, dot)", cx + 14, y + 3, 12, text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cx += step;
    ui->circle(cx, cy, 7, sf::Color(70, 200, 110), rim, 2);
    ui->line(cx - 3, cy, cx - 1, cy + 3, 2, sf::Color(20, 30, 24));
    ui->line(cx - 1, cy + 3, cx + 4, cy - 3, 2, sf::Color(20, 30, 24));
    ui->text("Accepted (green, check)", cx + 14, y + 3, 12, text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    cx += step;
    ui->circle(cx, cy, 7, sf::Color(235, 80, 70), rim, 2);
    ui->line(cx - 3, cy - 3, cx + 3, cy + 3, 2, sf::Color(250, 250, 255));
    ui->line(cx - 3, cy + 3, cx + 3, cy - 3, 2, sf::Color(250, 250, 255));
    ui->text("Rejected (red, cross)", cx + 14, y + 3, 12, text, Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
}
