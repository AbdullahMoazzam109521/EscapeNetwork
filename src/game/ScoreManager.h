#pragma once

// Heat, mistakes and stars for one mission.
//
// Heat is a gameplay meter, not a measure of algorithm cost.
//  - Route mission (non-negative travel costs): every street you drive adds its travel cost,
//    and the budget is  Heat Capacity = ceil(1.5 x reference optimal cost) + 2.
//  - Selection missions: every wrong choice adds a fixed mistake penalty; the budget is a
//    fixed number of heat points. The route formula is never used for them.
// Bellman-Ford keeps its real (negative) weights inside the algorithm; its heat comes only from
// the non-negative mistake penalty.
class ScoreManager
{
public:
    static const int MISTAKE_PENALTY = 1;
    static const int SELECTION_BUDGET = 4;      // heat points a selection mission can absorb

private:
    bool routeMission;
    int referenceCost;
    int heatValue;
    int capacityValue;
    int mistakeCount;
    int hintCount;
    bool assisted;

public:
    ScoreManager();

    // route = true for a route mission; referenceCost is then the optimal route cost.
    void start(bool route, int reference);
    void reset();

    void addMistake();
    void addHint();
    void addRouteHeat(int amount);
    void markAssisted();

    int heat() const;
    int capacity() const;
    int mistakes() const;
    int hints() const;
    bool isAssisted() const;
    bool isRoute() const;
    int reference() const;
    // true when the heat went over the budget (the mission is lost and may be restarted)
    bool isExhausted() const;

    // ceil(1.5 x cost) + 2
    static int routeCapacity(int cost);

    // Stars for a finished mission.
    //  valid     : the result passed validation
    //  routeCost : cost of the route that was driven (route missions only, otherwise ignored)
    // 0 stars: invalid result or budget exhausted.
    // Assisted play (Step / Run) earns at most 1 star.
    // Route missions: 3 = optimal cost and no mistakes; 2 = cost <= 1.25 x reference and at most
    // one mistake; 1 = finished inside the heat budget.
    // Other missions: 3 = no mistakes; 2 = one or two mistakes; 1 = finished inside the budget.
    int stars(bool valid, int routeCost) const;
};
