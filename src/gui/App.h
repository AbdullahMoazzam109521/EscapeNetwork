#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "Assets.h"
#include "Ui.h"
#include "Sounds.h"
#include "AnimationController.h"
#include "Renderer.h"
#include "StatePanel.h"
#include "../game/LevelManager.h"
#include "../game/MissionSession.h"

// The whole game window: menu, campaign map, level screen, result view and instructions.
class App
{
public:
    // screens
    static const int SCREEN_SPLASH = 0;
    static const int SCREEN_MENU = 1;
    static const int SCREEN_MAP = 2;
    static const int SCREEN_LEVEL = 3;
    static const int SCREEN_RESULT = 4;
    static const int SCREEN_HELP = 5;

    // button ids
    static const int B_START = 1;
    static const int B_HELP = 2;
    static const int B_QUIT = 3;
    static const int B_BACK = 10;
    static const int B_RUN = 20;
    static const int B_STEP = 21;
    static const int B_RESTART = 22;
    static const int B_HINT = 23;
    static const int B_ACCEPT = 24;
    static const int B_REJECT = 25;
    static const int B_MAP = 26;
    static const int B_ANSWER = 30;       // B_ANSWER + i for answer button i
    static const int B_NEXT = 40;
    static const int B_RETRY = 41;
    static const int B_RESET = 50;

    // layout of the level screen (window 1280 x 720)
    static const int CANVAS_X = 328;
    static const int CANVAS_Y = 74;
    static const int CANVAS_W = 700;
    static const int CANVAS_H = 440;

private:
    sf::RenderWindow window;
    Assets assets;
    Ui ui;
    Sounds sounds;
    AnimationController anim;
    Renderer renderer;
    StatePanel statePanel;
    sf::Clock frameClock;

    LevelManager manager;
    MissionSession* session;
    bool levelsLoaded;
    std::string loadError;
    std::string savePath;
    int levelIndex;

    int screen;
    float screenTime;
    ButtonSet buttons;
    int hoverId;
    float mouseX;
    float mouseY;
    int hoverVertex;
    int hoverEdge;
    int hoverCard;
    bool running;
    bool resetArmed;

    // level feedback
    int hintKind;
    int hintId;
    float hintTimer;
    std::string message;
    sf::Color messageColor;
    float endTimer;

    // campaign map: the figure walks from the mission just cleared to the next one
    bool travelPending;   // set when a mission is won, used the next time the map opens
    bool travelActive;    // the walk is playing now
    int travelFrom;       // mission the figure leaves from
    bool travelAutoStart; // 'Next mission' pressed: start the next mission when the walk ends
    float travelTime;     // seconds since the map opened

    // ---- core (App.cpp)
    void setScreen(int newScreen);
    void setMessage(const std::string& text, sf::Color color);
    void handleEvent(const sf::Event& event);
    void handleClick(float x, float y);
    void handleKey(int code);
    void update(float dt);
    void draw();
    void clickButton(int id);
    void startMission(int index);
    void drawTitleBar(const std::string& title, const ThemeColors& theme);

    // ---- menu, map, help, splash (AppMenu.cpp)
    void drawSplash();
    void buildMenu();
    void drawMenu();
    void buildMap();
    void drawMap();
    void nodePosition(int index, float& x, float& y) const;
    void pathPoint(int segment, float t, float& x, float& y) const;
    void drawMapFrame();
    void drawMapPath();
    void drawMapFigure(float x, float y);
    int cardAt(float mx, float my) const;
    void buildHelp();
    void drawHelp();
    void buildResult();
    void drawResult();

    // ---- level screen (AppLevel.cpp)
    void buildLevel();
    void drawLevel();
    void levelClick(float x, float y);
    void applyResult(int result);
    void drawHeat(float x, float y, float w);
    ThemeColors levelTheme() const;
    int levelAct() const;

public:
    App();
    ~App();

    void run();

    // used by the screenshot tool (main --shot ...)
    void debugScreen(int which);
    void debugMission(int index, int moves);
    void debugMistake();
    void debugFinish(int index);
    void debugProgress(const int* stars, int count);
    void debugRunFrames(int frames, float dt);
    bool debugSaveShot(const std::string& file);
};
