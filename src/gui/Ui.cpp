#include "Ui.h"
#include <cmath>

// ---------------- ButtonSet ----------------

ButtonSet::ButtonSet()
{
    count = 0;
}

void ButtonSet::clear()
{
    count = 0;
}

void ButtonSet::add(int id, const std::string& label, float x, float y, float w, float h)
{
    if (count >= MAX_BUTTONS)
    {
        return;
    }
    bx[count] = x;
    by[count] = y;
    bw[count] = w;
    bh[count] = h;
    ids[count] = id;
    enabled[count] = true;
    glow[count] = false;
    labels[count] = label;
    count++;
}

int ButtonSet::getCount() const
{
    return count;
}

int ButtonSet::indexOf(int id) const
{
    for (int i = 0; i < count; i++)
    {
        if (ids[i] == id)
        {
            return i;
        }
    }
    return -1;
}

void ButtonSet::setEnabled(int id, bool on)
{
    int i = indexOf(id);
    if (i >= 0)
    {
        enabled[i] = on;
    }
}

void ButtonSet::setGlow(int id, bool on)
{
    int i = indexOf(id);
    if (i >= 0)
    {
        glow[i] = on;
    }
}

void ButtonSet::setLabel(int id, const std::string& label)
{
    int i = indexOf(id);
    if (i >= 0)
    {
        labels[i] = label;
    }
}

bool ButtonSet::isEnabled(int id) const
{
    int i = indexOf(id);
    return i >= 0 && enabled[i];
}

int ButtonSet::hit(float mx, float my) const
{
    for (int i = 0; i < count; i++)
    {
        if (enabled[i] && mx >= bx[i] && mx <= bx[i] + bw[i] && my >= by[i] && my <= by[i] + bh[i])
        {
            return ids[i];
        }
    }
    return -1;
}

float ButtonSet::getX(int index) const
{
    return bx[index];
}

float ButtonSet::getY(int index) const
{
    return by[index];
}

float ButtonSet::getW(int index) const
{
    return bw[index];
}

float ButtonSet::getH(int index) const
{
    return bh[index];
}

int ButtonSet::getId(int index) const
{
    return ids[index];
}

bool ButtonSet::getEnabled(int index) const
{
    return enabled[index];
}

bool ButtonSet::getGlow(int index) const
{
    return glow[index];
}

const std::string& ButtonSet::getLabel(int index) const
{
    return labels[index];
}

static sf::Uint8 brighter(int value)
{
    value = value + 40;
    if (value > 255)
    {
        value = 255;
    }
    return (sf::Uint8)value;
}

// ---------------- Ui ----------------

Ui::Ui(sf::RenderWindow& renderWindow, Assets& loadedAssets)
{
    window = &renderWindow;
    assets = &loadedAssets;
    clockSeconds = 0;
}

void Ui::setClock(float seconds)
{
    clockSeconds = seconds;
}

float Ui::getClock() const
{
    return clockSeconds;
}

sf::RenderWindow& Ui::getWindow()
{
    return *window;
}

Assets& Ui::getAssets()
{
    return *assets;
}

const sf::Font& Ui::fontFor(int style) const
{
    if (style == FONT_BOLD)
    {
        return assets->getBold();
    }
    if (style == FONT_SERIF)
    {
        return assets->getSerif();
    }
    return assets->getRegular();
}

void Ui::background(const sf::Texture* texture, int darkness)
{
    sf::Vector2u size = window->getSize();
    if (texture != 0)
    {
        sf::Sprite sprite(*texture);
        sprite.setScale((float)size.x / (float)texture->getSize().x, (float)size.y / (float)texture->getSize().y);
        window->draw(sprite);
    }
    else
    {
        sf::RectangleShape plain(sf::Vector2f((float)size.x, (float)size.y));
        plain.setFillColor(sf::Color(30, 26, 40));
        window->draw(plain);
    }
    if (darkness > 0)
    {
        sf::RectangleShape shade(sf::Vector2f((float)size.x, (float)size.y));
        shade.setFillColor(sf::Color(0, 0, 0, (sf::Uint8)darkness));
        window->draw(shade);
    }
}

void Ui::image(const sf::Texture* texture, float x, float y, float w, float h)
{
    if (texture == 0)
    {
        return;
    }
    sf::Sprite sprite(*texture);
    sprite.setPosition(x, y);
    sprite.setScale(w / (float)texture->getSize().x, h / (float)texture->getSize().y);
    window->draw(sprite);
}

void Ui::text(const std::string& str, float x, float y, int size, sf::Color color, int font, int align)
{
    sf::Text t(sf::String::fromUtf8(str.begin(), str.end()), fontFor(font), (unsigned int)size);
    t.setFillColor(color);
    sf::FloatRect b = t.getLocalBounds();
    float left = x;
    if (align == ALIGN_CENTER)
    {
        left = x - (b.left + b.width / 2);
    }
    else if (align == ALIGN_RIGHT)
    {
        left = x - (b.left + b.width);
    }
    t.setPosition(std::floor(left), std::floor(y));
    window->draw(t);
}

float Ui::textWidth(const std::string& str, int size, int font) const
{
    sf::Text t(sf::String::fromUtf8(str.begin(), str.end()), fontFor(font), (unsigned int)size);
    return t.getLocalBounds().left + t.getLocalBounds().width;
}

// Splits str into words and fills lines up to width. If draw is false only counts.
static int layoutWords(const Ui& ui, const std::string& str, float width, int size, int font, float lineHeight, float x, float y, bool draw, Ui* drawer, sf::Color color)
{
    int lines = 0;
    std::string line;
    std::string word;
    int length = (int)str.size();
    for (int i = 0; i <= length; i++)
    {
        bool endOfWord = (i == length) || str[i] == ' ';
        if (!endOfWord)
        {
            word += str[i];
            continue;
        }
        std::string tryLine = line.size() == 0 ? word : line + " " + word;
        if (line.size() > 0 && ui.textWidth(tryLine, size, font) > width)
        {
            if (draw)
            {
                drawer->text(line, x, y + lines * lineHeight, size, color, font, Ui::ALIGN_LEFT);
            }
            lines++;
            line = word;
        }
        else
        {
            line = tryLine;
        }
        word = "";
    }
    if (line.size() > 0)
    {
        if (draw)
        {
            drawer->text(line, x, y + lines * lineHeight, size, color, font, Ui::ALIGN_LEFT);
        }
        lines++;
    }
    return lines;
}

int Ui::wrap(const std::string& str, float x, float y, float width, int size, sf::Color color, int font, float lineHeight)
{
    return layoutWords(*this, str, width, size, font, lineHeight, x, y, true, this, color);
}

int Ui::countWrapLines(const std::string& str, float width, int size, int font) const
{
    return layoutWords(*this, str, width, size, font, 1, 0, 0, false, 0, sf::Color::White);
}

void Ui::rect(float x, float y, float w, float h, sf::Color fill, sf::Color edge, float thickness)
{
    sf::RectangleShape shape(sf::Vector2f(w, h));
    shape.setPosition(x, y);
    shape.setFillColor(fill);
    shape.setOutlineColor(edge);
    shape.setOutlineThickness(thickness);
    window->draw(shape);
}

void Ui::roundRect(float x, float y, float w, float h, float radius, sf::Color fill, sf::Color edge, float thickness)
{
    const int steps = 6;
    sf::ConvexShape shape;
    shape.setPointCount(4 * (steps + 1));
    float cx[4] = { x + w - radius, x + w - radius, x + radius, x + radius };
    float cy[4] = { y + radius, y + h - radius, y + h - radius, y + radius };
    float start[4] = { -90.f, 0.f, 90.f, 180.f };
    int index = 0;
    for (int corner = 0; corner < 4; corner++)
    {
        for (int s = 0; s <= steps; s++)
        {
            float angle = (start[corner] + 90.f * s / steps) * 3.14159265f / 180.f;
            shape.setPoint(index, sf::Vector2f(cx[corner] + radius * std::cos(angle), cy[corner] + radius * std::sin(angle)));
            index++;
        }
    }
    shape.setFillColor(fill);
    shape.setOutlineColor(edge);
    shape.setOutlineThickness(thickness);
    window->draw(shape);
}

void Ui::circle(float x, float y, float r, sf::Color fill, sf::Color edge, float thickness)
{
    sf::CircleShape shape(r, 40);
    shape.setOrigin(r, r);
    shape.setPosition(x, y);
    shape.setFillColor(fill);
    shape.setOutlineColor(edge);
    shape.setOutlineThickness(thickness);
    window->draw(shape);
}

void Ui::polygon(float x, float y, float r, int sides, float rotation, sf::Color fill, sf::Color edge, float thickness)
{
    sf::CircleShape shape(r, (unsigned int)sides);
    shape.setOrigin(r, r);
    shape.setPosition(x, y);
    shape.setRotation(rotation);
    shape.setFillColor(fill);
    shape.setOutlineColor(edge);
    shape.setOutlineThickness(thickness);
    window->draw(shape);
}

void Ui::line(float x1, float y1, float x2, float y2, float thickness, sf::Color color)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = std::sqrt(dx * dx + dy * dy);
    if (length < 0.01f)
    {
        return;
    }
    sf::RectangleShape shape(sf::Vector2f(length, thickness));
    shape.setOrigin(0, thickness / 2);
    shape.setPosition(x1, y1);
    shape.setRotation(std::atan2(dy, dx) * 180.f / 3.14159265f);
    shape.setFillColor(color);
    window->draw(shape);
}

void Ui::star(float x, float y, float r, bool filled, sf::Color color)
{
    sf::ConvexShape shape;
    shape.setPointCount(10);
    for (int i = 0; i < 10; i++)
    {
        float radius = (i % 2 == 0) ? r : r * 0.45f;
        float angle = (-90.f + 36.f * i) * 3.14159265f / 180.f;
        shape.setPoint(i, sf::Vector2f(x + radius * std::cos(angle), y + radius * std::sin(angle)));
    }
    if (filled)
    {
        shape.setFillColor(color);
        shape.setOutlineColor(sf::Color(120, 80, 0));
    }
    else
    {
        shape.setFillColor(sf::Color(0, 0, 0, 90));
        shape.setOutlineColor(sf::Color(color.r, color.g, color.b, 150));
    }
    shape.setOutlineThickness(2);
    window->draw(shape);
}

void Ui::gauge(float x, float y, float w, float h, float fraction, sf::Color fill, sf::Color back, sf::Color edge)
{
    if (fraction < 0)
    {
        fraction = 0;
    }
    if (fraction > 1)
    {
        fraction = 1;
    }
    rect(x, y, w, h, back, edge, 2);
    if (fraction > 0)
    {
        rect(x, y, w * fraction, h, fill, sf::Color::Transparent, 0);
    }
}

void Ui::panel(float x, float y, float w, float h, const ThemeColors& theme)
{
    roundRect(x + 3, y + 4, w, h, 10, sf::Color(0, 0, 0, 70), sf::Color::Transparent, 0);
    roundRect(x, y, w, h, 10, theme.panel, theme.panelEdge, 3);
}

void Ui::drawButtons(const ButtonSet& buttons, const ThemeColors& theme, int hoverId)
{
    for (int i = 0; i < buttons.getCount(); i++)
    {
        float x = buttons.getX(i);
        float y = buttons.getY(i);
        float w = buttons.getW(i);
        float h = buttons.getH(i);
        bool on = buttons.getEnabled(i);
        bool hover = on && buttons.getId(i) == hoverId;

        sf::Color fill = theme.panel;
        if (hover)
        {
            fill = sf::Color(brighter(fill.r), brighter(fill.g), brighter(fill.b), 250);
        }
        if (!on)
        {
            fill = sf::Color(fill.r / 2, fill.g / 2, fill.b / 2, 200);
        }

        sf::Color edge = on ? theme.panelEdge : sf::Color(90, 90, 90);
        if (buttons.getGlow(i))
        {
            float pulse = 0.5f + 0.5f * std::sin(clockSeconds * 8.f);
            edge = sf::Color(255, (sf::Uint8)(200 + 55 * pulse), (sf::Uint8)(60 + 120 * pulse));
            roundRect(x - 4, y - 4, w + 8, h + 8, 12, sf::Color(255, 220, 90, (sf::Uint8)(60 + 80 * pulse)), sf::Color::Transparent, 0);
        }
        roundRect(x + 2, y + 3, w, h, 8, sf::Color(0, 0, 0, 80), sf::Color::Transparent, 0);
        roundRect(x, y, w, h, 8, fill, edge, hover ? 3.f : 2.f);

        sf::Color textColor = on ? theme.text : sf::Color(140, 140, 140);
        int size = h >= 50 ? 20 : 15;
        float width = textWidth(buttons.getLabel(i), size, FONT_BOLD);
        while (width > w - 12 && size > 10)
        {
            size--;
            width = textWidth(buttons.getLabel(i), size, FONT_BOLD);
        }
        text(buttons.getLabel(i), x + w / 2, y + h / 2 - size * 0.7f, size, textColor, FONT_BOLD, ALIGN_CENTER);
    }
}
