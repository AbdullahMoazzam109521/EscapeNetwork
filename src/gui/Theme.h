#pragma once
#include <SFML/Graphics.hpp>

// Colors for the four acts (and the menu / endless / sandbox screens).
// ACT 1 = sandstone and gold, ACT 2 = lapis and gold, ACT 3 = neon crystal, ACT 4 = brass gears.
struct ThemeColors
{
    sf::Color panel;        // fill of panels and buttons
    sf::Color panelEdge;    // border of panels
    sf::Color text;         // text on panels
    sf::Color title;        // headings
    sf::Color accent;       // highlights
    sf::Color hudTitle;     // heading color on the dark top bar
    sf::Color hudAccent;
    sf::Color nodeFill;
    sf::Color nodeEdge;
    sf::Color nodeText;
    sf::Color edge;         // lines between nodes
    sf::Color good;
    sf::Color bad;
};

class Theme
{
public:
    static ThemeColors get(int act);    // 1..4, anything else gives the menu theme
};
