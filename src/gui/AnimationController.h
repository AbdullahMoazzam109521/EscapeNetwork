#pragma once
#include <SFML/Graphics.hpp>

// A simple update loop for the interface: the timer that steps a running algorithm, the
// colour flash after a good or bad move, and the shake of the graph after a mistake.
// (The algorithms themselves are stepped by the session; this class only decides WHEN.)
class AnimationController
{
private:
    bool running;
    float stepTimer;
    float stepInterval;
    float flashTime;
    float flashLength;
    sf::Color flashColor;
    float shakeTime;
    float clockTime;

public:
    AnimationController();

    void update(float dt);

    void startRun();
    void stopRun();
    bool isRunning() const;
    // true once every stepInterval seconds while running
    bool stepDue();
    void setSpeed(float secondsPerStep);

    void flash(sf::Color color, float seconds);
    sf::Color flashNow() const;
    void shake(float seconds);
    // horizontal offset of the graph while it shakes (0 when still)
    float shakeOffset() const;
    float time() const;
};
