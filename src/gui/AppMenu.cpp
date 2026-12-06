#include "App.h"
#include <cmath>

// ------------------------------------------------------------------ splash and menu

void App::drawSplash()
{
    // The splash picture already contains the game title, so nothing is drawn over it except the prompt.
    ui.background(assets.getSplashPicture(), 0);
    float fade = screenTime < 0.8f ? screenTime / 0.8f : 1.f;
    ui.rect(0, 0, 1280, 720, sf::Color(0, 0, 0, (sf::Uint8)(255 * (1.f - fade))), sf::Color::Transparent, 0);
    float pulse = 0.8f + 0.2f * std::sin(ui.getClock() * 3.f);
    ui.roundRect(450, 664, 380, 38, 19, sf::Color(0, 0, 0, (sf::Uint8)(150 * fade)), sf::Color(120, 230, 235, (sf::Uint8)(170 * fade)), 2);
    ui.text("Click or press any key to start", 640, 673, 16, sf::Color(230, 245, 245, (sf::Uint8)(255 * pulse * fade)), Ui::FONT_REGULAR, Ui::ALIGN_CENTER);
}

void App::buildMenu()
{
    buttons.clear();
    buttons.add(B_START, "Start Campaign", 490, 360, 300, 60);
    buttons.add(B_HELP, "Instructions", 490, 436, 300, 60);
    buttons.add(B_QUIT, "Exit", 490, 512, 300, 60);
}

void App::drawMenu()
{
    ThemeColors theme = Theme::get(2);
    ui.background(assets.getMapPicture(), 120);
    ui.text("VAULT HEIST", 640, 90, 72, sf::Color(255, 226, 150), Ui::FONT_SERIF, Ui::ALIGN_CENTER);
    ui.text("THE ESCAPE NETWORK", 640, 180, 36, sf::Color(240, 240, 250), Ui::FONT_BOLD, Ui::ALIGN_CENTER);
    ui.text("The vault is open and the city is closing in. Find every safe route out.", 640, 250, 18, sf::Color(235, 230, 215), Ui::FONT_REGULAR, Ui::ALIGN_CENTER);
    ui.text("Ten missions, five graph-algorithm families", 640, 282, 16, sf::Color(220, 215, 200), Ui::FONT_REGULAR, Ui::ALIGN_CENTER);
    ui.drawButtons(buttons, theme, hoverId);
    if (!levelsLoaded)
    {
        ui.roundRect(240, 600, 800, 70, 10, sf::Color(60, 14, 14, 240), sf::Color(235, 80, 70), 3);
        ui.wrap("Could not load levels/escape_levels.txt: " + loadError, 256, 612, 770, 15, sf::Color(255, 190, 180), Ui::FONT_REGULAR, 19);
        buttons.setEnabled(B_START, false);
    }
    ui.text("Progress: " + std::to_string(manager.totalStars()) + " / 30 stars     M = sound on/off     Esc = back", 640, 680, 14, sf::Color(220, 215, 200), Ui::FONT_REGULAR, Ui::ALIGN_CENTER);
}

// ------------------------------------------------------------------ campaign map

void App::buildMap()
{
    buttons.clear();
    buttons.add(B_BACK, "Main menu", 40, 660, 170, 44);
    buttons.add(B_RESET, "Reset progress", 1040, 660, 200, 44);
}

// Centre of each mission circle on the map picture, in window pixels (1280 x 720).
// Measured on the 1376 x 768 picture, then scaled by 0.93 (x) and 0.9375 (y).
// Order: 1.1, 1.2, 2.1, 2.2, 3.1, 3.2, 4.1, 4.2, 5.1, 5.2 (the same as the mission index).
void App::nodePosition(int index, float& x, float& y) const
{
    const float px[10] = { 170, 316, 336, 485, 654, 792, 792, 1038, 1040, 1169 };
    const float py[10] = { 573, 544, 368, 270, 459, 528, 269, 368, 165, 216 };
    x = px[index];
    y = py[index];
}

int App::cardAt(float mx, float my) const
{
    for (int i = 0; i < 10; i++)
    {
        float x = 0;
        float y = 0;
        nodePosition(i, x, y);
        float dx = mx - x;
        float dy = my - y;
        if (dx * dx + dy * dy <= 46.f * 46.f)
        {
            return i;
        }
    }
    return -1;
}

// A point on the dotted road from mission 'segment' to mission 'segment + 1'. t goes from 0 to 1.
// The road is a bent line: bend[] says how far each stretch bows out (0 = straight, the sign picks the side).
void App::pathPoint(int segment, float t, float& x, float& y) const
{
    const float bend[9] = { -0.12f, -0.60f, 0.10f, 0.30f, -0.05f, 0.35f, 0.12f, 0.25f, 0.20f };
    float x1 = 0;
    float y1 = 0;
    float x2 = 0;
    float y2 = 0;
    nodePosition(segment, x1, y1);
    nodePosition(segment + 1, x2, y2);
    float controlX = (x1 + x2) / 2 + (y2 - y1) * bend[segment];
    float controlY = (y1 + y2) / 2 - (x2 - x1) * bend[segment];
    float u = 1 - t;
    x = u * u * x1 + 2 * u * t * controlX + t * t * x2;
    y = u * u * y1 + 2 * u * t * controlY + t * t * y2;
}

// Dotted road between the missions. The dots are bright after the mission before them is cleared.
void App::drawMapPath()
{
    const int steps = 48;
    for (int segment = 0; segment < 9; segment++)
    {
        bool lit = levelsLoaded && manager.isCleared(segment);
        float lastX = 0;
        float lastY = 0;
        pathPoint(segment, 0, lastX, lastY);
        float travelled = 0;
        for (int step = 1; step <= steps; step++)
        {
            float x = 0;
            float y = 0;
            pathPoint(segment, step / (float)steps, x, y);
            float dx = x - lastX;
            float dy = y - lastY;
            travelled += std::sqrt(dx * dx + dy * dy);
            if (travelled >= 15.f)
            {
                travelled = 0;
                ui.circle(x, y, 7, sf::Color(110, 240, 235, lit ? 70 : 35), sf::Color::Transparent, 0);
                ui.circle(x, y, 3.5f, sf::Color(130, 245, 240, lit ? 255 : 140), sf::Color::Transparent, 0);
            }
            lastX = x;
            lastY = y;
        }
    }
}

// Thin tech border with a corner bracket and a blue gem in each corner.
void App::drawMapFrame()
{
    sf::Color line(110, 225, 235, 170);
    ui.rect(8, 8, 1264, 704, sf::Color::Transparent, sf::Color(110, 225, 235, 90), 2);
    const float cx[4] = { 8, 1272, 8, 1272 };
    const float cy[4] = { 8, 8, 712, 712 };
    const float dx[4] = { 1, -1, 1, -1 };
    const float dy[4] = { 1, 1, -1, -1 };
    for (int i = 0; i < 4; i++)
    {
        ui.line(cx[i], cy[i], cx[i] + dx[i] * 56, cy[i], 4, line);
        ui.line(cx[i], cy[i], cx[i], cy[i] + dy[i] * 56, 4, line);
        ui.circle(cx[i] + dx[i] * 15, cy[i] + dy[i] * 15, 7, sf::Color(40, 170, 230), sf::Color(200, 245, 255), 2);
    }
}

// The little "you are here" figure; (x, y) is the centre of its head circle's body.
void App::drawMapFigure(float x, float y)
{
    ui.circle(x, y, 15, sf::Color(14, 30, 48), sf::Color(120, 235, 240), 2);
    ui.circle(x, y - 4, 4.5f, sf::Color(120, 235, 240), sf::Color::Transparent, 0);
    ui.roundRect(x - 7, y + 2, 14, 8, 4, sf::Color(120, 235, 240), sf::Color::Transparent, 0);
}

void App::drawMap()
{
    ThemeColors theme = Theme::get(2);
    ui.background(assets.getMapPicture(), 0);
    drawMapFrame();
    drawMapPath();

    // one name plate for each act, placed over its part of the city
    const float plateX[5] = { 372, 378, 780, 744, 1033 };
    const float plateY[5] = { 659, 112, 660, 136, 56 };
    const char* lineA[5] = { "Vault District &", "Neon Highway", "Underground", "Tactical Safehouse", "Coastal Bridge" };
    const char* lineB[5] = { "Surveillance Grid", "Overpass", "Subway Tunnel", "Rooftops", "& Airfield" };
    for (int a = 0; a < 5; a++)
    {
        ui.roundRect(plateX[a] - 100, plateY[a] - 30, 200, 60, 8, sf::Color(8, 16, 30, 225), sf::Color(90, 210, 225, 220), 2);
        ui.text("ACT " + std::to_string(a + 1), plateX[a], plateY[a] - 27, 12, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_CENTER);
        ui.text(lineA[a], plateX[a], plateY[a] - 13, 15, sf::Color(205, 245, 245), Ui::FONT_BOLD, Ui::ALIGN_CENTER);
        ui.text(lineB[a], plateX[a], plateY[a] + 5, 15, sf::Color(205, 245, 245), Ui::FONT_BOLD, Ui::ALIGN_CENTER);
    }

    // the mission the player should do next = the first one not cleared yet
    int currentMission = -1;
    if (levelsLoaded)
    {
        for (int i = 0; i < 10 && currentMission < 0; i++)
        {
            if (!manager.isCleared(i))
            {
                currentMission = i;
            }
        }
    }

    for (int i = 0; i < 10; i++)
    {
        if (!levelsLoaded)
        {
            break;
        }
        float x = 0;
        float y = 0;
        nodePosition(i, x, y);
        const LevelData* d = manager.get(i);
        bool hover = (i == hoverCard);
        bool cleared = manager.isCleared(i);
        bool current = (i == currentMission);
        // while the figure is still walking, the next mission only gets its figure on arrival
        bool figureHere = current && !travelActive;
        int stars = manager.getStars(i);
        float pulse = 0.5f + 0.5f * std::sin(ui.getClock() * 4.f);

        if (current)
        {
            ui.circle(x, y, 50 + 4 * pulse, sf::Color(255, 210, 90, (sf::Uint8)(40 + 40 * pulse)), sf::Color::Transparent, 0);
        }
        if (hover)
        {
            ui.circle(x, y, 52, sf::Color(130, 245, 250, 70), sf::Color::Transparent, 0);
        }
        sf::Color ring(205, 165, 85);
        if (cleared)
        {
            ring = sf::Color(90, 225, 130);
        }
        if (hover)
        {
            ring = sf::Color(150, 245, 250);
        }
        ui.circle(x + 2, y + 4, 38, sf::Color(0, 0, 0, 110), sf::Color::Transparent, 0);
        ui.circle(x, y, 38, sf::Color(14, 22, 36, 245), ring, 5);
        ui.circle(x, y, 30, sf::Color::Transparent, sf::Color(ring.r, ring.g, ring.b, 120), 2);
        ui.text(std::to_string(d->act) + "." + std::to_string(d->level), x, y - 14, 22, sf::Color(150, 240, 240), Ui::FONT_BOLD, Ui::ALIGN_CENTER);

        if (cleared)
        {
            for (int s = 0; s < 3; s++)
            {
                ui.star(x - 20 + s * 20.f, y - 58, 8, s < stars, sf::Color(255, 205, 60));
            }
        }
        else if (current)
        {
            // little "you are here" figure
            if (figureHere)
            {
                drawMapFigure(x, y - 60);
            }
        }
    }

    // the walk: the figure leaves the mission just cleared and follows the road to the next one
    if (travelActive && levelsLoaded && travelFrom >= 0 && travelFrom < 9)
    {
        const float wait = 0.6f;
        const float walk = 2.2f;
        float t = (travelTime - wait) / walk;
        if (t < 0)
        {
            t = 0;
        }
        if (t > 1)
        {
            t = 1;
        }
        float e = t * t * (3.f - 2.f * t);   // ease in and out
        float x = 0;
        float y = 0;
        pathPoint(travelFrom, e, x, y);
        // glowing trail behind the figure
        for (int k = 1; k <= 8; k++)
        {
            float te = e - k * 0.025f;
            if (te < 0)
            {
                break;
            }
            float tx2 = 0;
            float ty2 = 0;
            pathPoint(travelFrom, te, tx2, ty2);
            ui.circle(tx2, ty2, 7.f - k * 0.6f, sf::Color(255, 210, 90, (sf::Uint8)(170 - k * 18)), sf::Color::Transparent, 0);
        }
        bool walking = (t > 0 && t < 1);
        float bob = walking ? 5.f * std::fabs(std::sin(travelTime * 11.f)) : 0.f;
        float lift = 60.f - 30.f * std::sin(t * 3.14159f);   // floats above the node, drops onto the road while walking
        float since = travelTime - (wait + walk);
        float hop = (since > 0 && since < 0.6f) ? 14.f * std::sin(since / 0.6f * 3.14159f) : 0.f;
        ui.circle(x, y + 2, 9, sf::Color(0, 0, 0, 110), sf::Color::Transparent, 0);
        drawMapFigure(x, y - lift - bob - hop);
    }

    // title, hint and progress
    ui.roundRect(430, 10, 420, 38, 10, sf::Color(8, 16, 30, 230), sf::Color(110, 225, 235, 230), 2);
    ui.text("CAMPAIGN MAP: THE VAULT HEIST", 640, 18, 20, sf::Color(150, 240, 240), Ui::FONT_BOLD, Ui::ALIGN_CENTER);
    ui.roundRect(540, 54, 200, 24, 10, sf::Color(0, 0, 0, 140), sf::Color::Transparent, 0);
    ui.text("Click a mission to play it", 640, 58, 13, sf::Color(225, 235, 240), Ui::FONT_REGULAR, Ui::ALIGN_CENTER);
    ui.roundRect(44, 16, 290, 32, 10, sf::Color(8, 16, 30, 230), sf::Color(110, 225, 235, 230), 2);
    ui.text("Stars " + std::to_string(manager.totalStars()) + " / 30     Cleared " + std::to_string(manager.clearedCount()) + " / 10", 189, 22, 15, sf::Color(255, 226, 150), Ui::FONT_BOLD, Ui::ALIGN_CENTER);

    ui.drawButtons(buttons, theme, hoverId);

    // card that follows the mouse: mission name, topic and stars
    if (hoverCard >= 0 && levelsLoaded)
    {
        float x = 0;
        float y = 0;
        nodePosition(hoverCard, x, y);
        const LevelData* d = manager.get(hoverCard);
        int stars = manager.getStars(hoverCard);
        float tw = 280;
        float th = 108;
        float tx = x + 54;
        float ty = y - th / 2;
        if (tx + tw > 1264)
        {
            tx = x - 54 - tw;
        }
        if (ty < 84)
        {
            ty = 84;
        }
        if (ty + th > 650)
        {
            ty = 650 - th;
        }
        ui.roundRect(tx + 3, ty + 4, tw, th, 10, sf::Color(0, 0, 0, 110), sf::Color::Transparent, 0);
        ui.roundRect(tx, ty, tw, th, 10, sf::Color(10, 16, 30, 245), sf::Color(110, 235, 240), 2);
        ui.text(std::to_string(d->act) + "." + std::to_string(d->level) + "  " + d->title, tx + 14, ty + 8, 18, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
        ui.wrap(d->topic, tx + 14, ty + 36, tw - 28, 13, sf::Color(215, 225, 235), Ui::FONT_REGULAR, 17);
        if (stars > 0)
        {
            for (int s = 0; s < 3; s++)
            {
                ui.star(tx + 26 + s * 26.f, ty + th - 16, 9, s < stars, sf::Color(255, 205, 60));
            }
            ui.text("CLEARED", tx + tw - 14, ty + th - 25, 13, sf::Color(120, 230, 150), Ui::FONT_BOLD, Ui::ALIGN_RIGHT);
        }
        else
        {
            ui.text("not cleared yet", tx + 14, ty + th - 26, 13, sf::Color(190, 195, 205), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
        }
    }
}

// ------------------------------------------------------------------ instructions

void App::buildHelp()
{
    buttons.clear();
    buttons.add(B_BACK, "Back", 20, 664, 150, 44);
}

void App::drawHelp()
{
    ThemeColors theme = Theme::get(2);
    ui.background(assets.getMapPicture(), 170);
    ui.text("Instructions", 640, 12, 38, sf::Color(255, 226, 150), Ui::FONT_SERIF, Ui::ALIGN_CENTER);
    ui.roundRect(20, 66, 610, 590, 10, sf::Color(12, 14, 26, 235), theme.panelEdge, 2);
    float y = 76;
    ui.text("How to play", 36, y, 20, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    y += 30;
    std::string lines[10];
    lines[9] = "Quick start: 1) pick a mission on the Campaign map. 2) Read the Mission box on the left. 3) Click the district or street the algorithm would choose next. Stuck? Press Hint, or Step to watch one correct move.";
    lines[0] = "Each mission is a small map: districts are vertices, streets are edges, the number on a street is its travel cost (or capacity).";
    lines[1] = "Read the mission, then carry out the algorithm yourself: click the district or street the algorithm would choose next, or press Accept / Reject or an answer button.";
    lines[2] = "A wrong choice is a mistake: it adds heat, shakes the map and tells you what the algorithm expects.";
    lines[3] = "Run plays the algorithm to the end of the stage at an even pace, Step plays one correct move, Restart starts the mission again. Hint names the next move and costs 1 heat. Run, Step and the missions finished with them give at most 1 star.";
    lines[4] = "Heat is a budget, not a score: on a route mission every street you drive adds its travel cost (budget = 1.5 x the best route + 2); on other missions every mistake adds 1 (budget 4). Go over and the alarm sounds: restart the mission.";
    lines[5] = "Stars: 3 = no mistakes (route: the best route), 2 = at most two mistakes (route: within 1.25 x the best cost and one mistake), 1 = finished inside the heat budget.";
    lines[6] = "The state panel on the right shows what the algorithm knows right now: queue or stack, distance table, components, in-degrees, flow.";
    lines[7] = "Keys: Space = Step, Enter = Run / Pause, R = Restart, H = Hint, M = sound on/off, Esc = back.";
    lines[8] = "";
    for (int k = 0; k < 9; k++)
    {
        int i = (k == 0) ? 9 : k - 1;
        int n = ui.wrap(lines[i], 36, y, 580, 14, sf::Color(235, 230, 215), Ui::FONT_REGULAR, 18);
        y += n * 18 + 8;
    }

    ui.roundRect(650, 66, 610, 590, 10, sf::Color(12, 14, 26, 235), theme.panelEdge, 2);
    ui.text("What the colours and shapes mean", 666, 76, 20, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    renderer.drawLegend(670, 112, theme);
    ui.text("Colour is never the only cue: every state also has a ring, dots, a mark or a line style.", 666, 316, 13, sf::Color(220, 215, 200), Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    ui.text("Missions", 666, 350, 20, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    std::string missions[5];
    missions[0] = "Act 1  Maps and Questions: graph representations, BFS, DFS, components, cycles";
    missions[1] = "Act 2  Fastest Escape: Dijkstra shortest route, Bellman-Ford with negative streets";
    missions[2] = "Act 3  Cheapest Network: Kruskal with Union-Find, Prim with a binary heap";
    missions[3] = "Act 4  Order and Teams: topological order (Kahn), two-colouring a graph";
    missions[4] = "Act 5  Weak Points and Flow: bridges, articulation points, maximum flow";
    float my = 380;
    for (int i = 0; i < 5; i++)
    {
        int n = ui.wrap(missions[i], 666, my, 580, 14, sf::Color(235, 230, 215), Ui::FONT_REGULAR, 18);
        my += n * 18 + 6;
    }
    ui.drawButtons(buttons, theme, hoverId);
}

// ------------------------------------------------------------------ result

void App::buildResult()
{
    buttons.clear();
    buttons.add(B_RETRY, "Try again", 300, 650, 200, 46);
    buttons.add(B_MAP, "Campaign map", 520, 650, 200, 46);
    if (session != 0 && session->hasWon() && levelIndex + 1 < manager.levelCount())
    {
        buttons.add(B_NEXT, "Next mission", 740, 650, 200, 46);
        buttons.setGlow(B_NEXT, true);
    }
}

void App::drawResult()
{
    if (session == 0)
    {
        return;
    }
    const LevelData* data = session->level();
    ThemeColors theme = Theme::get(2);
    ui.background(assets.getLevelBackground(data->act, data->level), 150);
    ui.roundRect(120, 20, 1040, 616, 12, sf::Color(12, 14, 26, 240), session->hasWon() ? sf::Color(70, 200, 110) : sf::Color(235, 80, 70), 4);
    if (session->hasWon())
    {
        ui.text("MISSION COMPLETE", 640, 28, 40, sf::Color(255, 226, 150), Ui::FONT_SERIF, Ui::ALIGN_CENTER);
    }
    else
    {
        ui.text("ALARM - MISSION FAILED", 640, 28, 40, sf::Color(255, 150, 140), Ui::FONT_SERIF, Ui::ALIGN_CENTER);
    }
    ui.text("Mission " + std::to_string(data->act) + "." + std::to_string(data->level) + "  " + data->title, 640, 80, 20, sf::Color(240, 240, 250), Ui::FONT_BOLD, Ui::ALIGN_CENTER);
    for (int s = 0; s < 3; s++)
    {
        ui.star(560 + s * 80, 138, 30, s < session->stars(), sf::Color(255, 205, 60));
    }
    std::string stats = "Heat " + std::to_string(session->heat()) + " / " + std::to_string(session->capacity()) + "     Mistakes " + std::to_string(session->mistakes()) + "     Moves " + std::to_string(session->moves());
    if (session->usedAssist())
    {
        stats += "     Assisted (Step / Run): 1 star at most";
    }
    ui.text(stats, 640, 182, 16, sf::Color(235, 230, 215), Ui::FONT_REGULAR, Ui::ALIGN_CENTER);

    float y = 214;
    if (!session->hasWon())
    {
        ui.text("What happened", 150, y, 18, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
        y += 26;
        int n = ui.wrap(session->failure() + " Restart the mission and try again: heat resets to zero.", 150, y, 960, 15, sf::Color(255, 190, 180), Ui::FONT_REGULAR, 19);
        y += n * 19 + 12;
    }
    ui.text("Reference answer", 150, y, 18, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    y += 26;
    // the reference answer has one line per finished stage
    const std::string& ref = session->referenceAnswer();
    std::string line;
    int size = 13;
    for (size_t i = 0; i <= ref.size(); i++)
    {
        if (i == ref.size() || ref[i] == '\n')
        {
            if (!line.empty())
            {
                int n = ui.wrap(line, 150, y, 960, size, sf::Color(235, 230, 215), Ui::FONT_REGULAR, 17);
                y += n * 17 + 4;
            }
            line = "";
        }
        else
        {
            line += ref[i];
        }
    }
    y += 8;
    ui.text("Why it works", 150, y, 18, sf::Color(255, 205, 60), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    y += 26;
    ui.wrap(session->explanation(), 150, y, 960, 14, sf::Color(235, 230, 215), Ui::FONT_REGULAR, 18);
    ui.drawButtons(buttons, theme, hoverId);
}
