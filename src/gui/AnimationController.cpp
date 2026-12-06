#include "AnimationController.h"
#include <cmath>

AnimationController::AnimationController()
{
    running = false;
    stepTimer = 0;
    stepInterval = 0.55f;
    flashTime = 0;
    flashLength = 1;
    flashColor = sf::Color::Transparent;
    shakeTime = 0;
    clockTime = 0;
}

void AnimationController::update(float dt)
{
    clockTime += dt;
    if (running)
    {
        stepTimer += dt;
    }
    if (flashTime > 0)
    {
        flashTime -= dt;
    }
    if (shakeTime > 0)
    {
        shakeTime -= dt;
    }
}

void AnimationController::startRun()
{
    running = true;
    stepTimer = stepInterval;
}

void AnimationController::stopRun()
{
    running = false;
    stepTimer = 0;
}

bool AnimationController::isRunning() const
{
    return running;
}

bool AnimationController::stepDue()
{
    if (!running)
    {
        return false;
    }
    if (stepTimer >= stepInterval)
    {
        stepTimer = 0;
        return true;
    }
    return false;
}

void AnimationController::setSpeed(float secondsPerStep)
{
    stepInterval = secondsPerStep;
}

void AnimationController::flash(sf::Color color, float seconds)
{
    flashColor = color;
    flashTime = seconds;
    flashLength = seconds;
}

sf::Color AnimationController::flashNow() const
{
    if (flashTime <= 0 || flashLength <= 0)
    {
        return sf::Color::Transparent;
    }
    float fraction = flashTime / flashLength;
    return sf::Color(flashColor.r, flashColor.g, flashColor.b, (sf::Uint8)(flashColor.a * fraction));
}

void AnimationController::shake(float seconds)
{
    shakeTime = seconds;
}

float AnimationController::shakeOffset() const
{
    if (shakeTime <= 0)
    {
        return 0;
    }
    return std::sin(shakeTime * 60.f) * 6.f * (shakeTime > 0.3f ? 1.f : shakeTime / 0.3f);
}

float AnimationController::time() const
{
    return clockTime;
}
