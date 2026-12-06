#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "Assets.h"
#include "Theme.h"

// A fixed list of clickable buttons for one screen.
class ButtonSet
{
public:
    static const int MAX_BUTTONS = 24;

private:
    float bx[MAX_BUTTONS];
    float by[MAX_BUTTONS];
    float bw[MAX_BUTTONS];
    float bh[MAX_BUTTONS];
    int ids[MAX_BUTTONS];
    bool enabled[MAX_BUTTONS];
    bool glow[MAX_BUTTONS];
    std::string labels[MAX_BUTTONS];
    int count;

public:
    ButtonSet();

    void clear();
    void add(int id, const std::string& label, float x, float y, float w, float h);
    int getCount() const;
    void setEnabled(int id, bool on);
    void setGlow(int id, bool on);
    void setLabel(int id, const std::string& label);
    bool isEnabled(int id) const;
    int hit(float mx, float my) const;         // id of the enabled button under the mouse, or -1
    int indexOf(int id) const;

    float getX(int index) const;
    float getY(int index) const;
    float getW(int index) const;
    float getH(int index) const;
    int getId(int index) const;
    bool getEnabled(int index) const;
    bool getGlow(int index) const;
    const std::string& getLabel(int index) const;
};

// Drawing helpers shared by all screens.
class Ui
{
public:
    static const int FONT_REGULAR = 0;
    static const int FONT_BOLD = 1;
    static const int FONT_SERIF = 2;
    static const int ALIGN_LEFT = 0;
    static const int ALIGN_CENTER = 1;
    static const int ALIGN_RIGHT = 2;

private:
    sf::RenderWindow* window;
    Assets* assets;
    float clockSeconds;

    const sf::Font& fontFor(int style) const;

public:
    Ui(sf::RenderWindow& renderWindow, Assets& loadedAssets);

    void setClock(float seconds);
    float getClock() const;
    sf::RenderWindow& getWindow();
    Assets& getAssets();

    void background(const sf::Texture* texture, int darkness);
    void image(const sf::Texture* texture, float x, float y, float w, float h);
    void text(const std::string& str, float x, float y, int size, sf::Color color, int font, int align);
    float textWidth(const std::string& str, int size, int font) const;
    int wrap(const std::string& str, float x, float y, float width, int size, sf::Color color, int font, float lineHeight);
    int countWrapLines(const std::string& str, float width, int size, int font) const;

    void rect(float x, float y, float w, float h, sf::Color fill, sf::Color edge, float thickness);
    void roundRect(float x, float y, float w, float h, float radius, sf::Color fill, sf::Color edge, float thickness);
    void circle(float x, float y, float r, sf::Color fill, sf::Color edge, float thickness);
    void polygon(float x, float y, float r, int sides, float rotation, sf::Color fill, sf::Color edge, float thickness);
    void line(float x1, float y1, float x2, float y2, float thickness, sf::Color color);
    void star(float x, float y, float r, bool filled, sf::Color color);
    void gauge(float x, float y, float w, float h, float fraction, sf::Color fill, sf::Color back, sf::Color edge);

    void panel(float x, float y, float w, float h, const ThemeColors& theme);
    void drawButtons(const ButtonSet& buttons, const ThemeColors& theme, int hoverId);
};
