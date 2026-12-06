#include "ScoreManager.h"

ScoreManager::ScoreManager()
{
    reset();
    routeMission = false;
    referenceCost = 0;
    capacityValue = SELECTION_BUDGET;
}

void ScoreManager::reset()
{
    heatValue = 0;
    mistakeCount = 0;
    hintCount = 0;
    assisted = false;
}

void ScoreManager::start(bool route, int reference)
{
    reset();
    routeMission = route;
    referenceCost = reference;
    if (route)
    {
        capacityValue = routeCapacity(reference);
    }
    else
    {
        capacityValue = SELECTION_BUDGET;
    }
}

int ScoreManager::routeCapacity(int cost)
{
    if (cost < 0)
    {
        cost = 0;
    }
    return (3 * cost + 1) / 2 + 2;
}

void ScoreManager::addMistake()
{
    mistakeCount++;
    heatValue += MISTAKE_PENALTY;
}

void ScoreManager::addHint()
{
    // a hint is paid for like a mistake
    hintCount++;
    mistakeCount++;
    heatValue += MISTAKE_PENALTY;
}

void ScoreManager::addRouteHeat(int amount)
{
    if (amount > 0)
    {
        heatValue += amount;
    }
}

void ScoreManager::markAssisted()
{
    assisted = true;
}

int ScoreManager::heat() const
{
    return heatValue;
}

int ScoreManager::capacity() const
{
    return capacityValue;
}

int ScoreManager::mistakes() const
{
    return mistakeCount;
}

int ScoreManager::hints() const
{
    return hintCount;
}

bool ScoreManager::isAssisted() const
{
    return assisted;
}

bool ScoreManager::isRoute() const
{
    return routeMission;
}

int ScoreManager::reference() const
{
    return referenceCost;
}

bool ScoreManager::isExhausted() const
{
    return heatValue > capacityValue;
}

int ScoreManager::stars(bool valid, int routeCost) const
{
    if (!valid || isExhausted())
    {
        return 0;
    }
    if (assisted)
    {
        return 1;
    }
    if (routeMission)
    {
        if (routeCost == referenceCost && mistakeCount == 0)
        {
            return 3;
        }
        if (routeCost * 4 <= referenceCost * 5 && mistakeCount <= 1)
        {
            return 2;
        }
        return 1;
    }
    if (mistakeCount == 0)
    {
        return 3;
    }
    if (mistakeCount <= 2)
    {
        return 2;
    }
    return 1;
}
