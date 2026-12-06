#include "Theme.h"

ThemeColors Theme::get(int act)
{
    ThemeColors t;
    t.good = sf::Color(90, 220, 120);
    t.bad = sf::Color(235, 80, 70);

    if (act == 1)
    {
        t.panel = sf::Color(214, 184, 130, 235);
        t.panelEdge = sf::Color(120, 80, 30);
        t.text = sf::Color(60, 36, 14);
        t.title = sf::Color(255, 226, 150);
        t.accent = sf::Color(255, 200, 60);
        t.nodeFill = sf::Color(236, 186, 52);
        t.nodeEdge = sf::Color(130, 84, 20);
        t.nodeText = sf::Color(70, 38, 8);
        t.edge = sf::Color(140, 100, 50);
    }
    else if (act == 2)
    {
        t.panel = sf::Color(18, 36, 86, 235);
        t.panelEdge = sf::Color(230, 190, 80);
        t.text = sf::Color(240, 232, 205);
        t.title = sf::Color(255, 218, 110);
        t.accent = sf::Color(255, 200, 60);
        t.nodeFill = sf::Color(38, 82, 170);
        t.nodeEdge = sf::Color(235, 190, 80);
        t.nodeText = sf::Color(255, 244, 210);
        t.edge = sf::Color(225, 190, 90);
    }
    else if (act == 3)
    {
        t.panel = sf::Color(14, 16, 40, 232);
        t.panelEdge = sf::Color(60, 220, 255);
        t.text = sf::Color(200, 240, 255);
        t.title = sf::Color(110, 240, 255);
        t.accent = sf::Color(255, 70, 200);
        t.nodeFill = sf::Color(24, 30, 70);
        t.nodeEdge = sf::Color(70, 220, 255);
        t.nodeText = sf::Color(220, 250, 255);
        t.edge = sf::Color(80, 200, 255);
    }
    else if (act == 4)
    {
        t.panel = sf::Color(58, 36, 20, 235);
        t.panelEdge = sf::Color(205, 140, 70);
        t.text = sf::Color(250, 226, 190);
        t.title = sf::Color(255, 190, 100);
        t.accent = sf::Color(255, 160, 50);
        t.nodeFill = sf::Color(176, 104, 50);
        t.nodeEdge = sf::Color(255, 205, 120);
        t.nodeText = sf::Color(255, 244, 220);
        t.edge = sf::Color(210, 150, 80);
    }
    else
    {
        t.panel = sf::Color(20, 20, 30, 220);
        t.panelEdge = sf::Color(240, 200, 90);
        t.text = sf::Color(240, 236, 220);
        t.title = sf::Color(255, 214, 100);
        t.accent = sf::Color(255, 200, 60);
        t.nodeFill = sf::Color(60, 70, 120);
        t.nodeEdge = sf::Color(240, 200, 90);
        t.nodeText = sf::Color(255, 255, 255);
        t.edge = sf::Color(200, 190, 150);
    }
    t.hudTitle = t.title;
    t.hudAccent = t.accent;
    if (act == 1)
    {
        t.title = sf::Color(125, 68, 14);
        t.accent = sf::Color(160, 90, 16);
    }
    return t;
}
