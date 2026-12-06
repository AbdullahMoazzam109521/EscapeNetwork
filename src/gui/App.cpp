#include "App.h"

App::App()
    : window(sf::VideoMode(1280, 720), "Vault Heist: The Escape Network", sf::Style::Titlebar | sf::Style::Close),
      ui(window, assets),
      renderer(ui)
{
    window.setFramerateLimit(60);
    sounds.load(assets.path("assets/sounds"));
    savePath = assets.path("saves/progress.txt");
    session = 0;
    levelIndex = 0;
    screen = SCREEN_MENU;
    screenTime = 0;
    hoverId = -1;
    mouseX = 0;
    mouseY = 0;
    hoverVertex = -1;
    hoverEdge = -1;
    hoverCard = -1;
    running = true;
    resetArmed = false;
    hintKind = AlgoRunner::MOVE_NONE;
    hintId = 0;
    hintTimer = 0;
    messageColor = sf::Color::White;
    endTimer = 0;
    travelPending = false;
    travelActive = false;
    travelAutoStart = false;
    travelFrom = 0;
    travelTime = 0;

    levelsLoaded = manager.load(assets.path("levels/escape_levels.txt"));
    if (levelsLoaded)
    {
        manager.loadProgress(savePath);
    }
    else
    {
        loadError = manager.getError();
    }
    if (assets.getSplashPicture() != 0)
    {
        setScreen(SCREEN_SPLASH);
    }
    else
    {
        setScreen(SCREEN_MENU);
    }
}

App::~App()
{
    delete session;
}

void App::run()
{
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            handleEvent(event);
        }
        float dt = frameClock.restart().asSeconds();
        if (dt > 0.1f)
        {
            dt = 0.1f;
        }
        update(dt);
        draw();
        window.display();
    }
}

void App::setScreen(int newScreen)
{
    screen = newScreen;
    screenTime = 0;
    travelActive = false;
    anim.stopRun();
    hoverId = -1;
    resetArmed = false;
    if (screen == SCREEN_SPLASH)
    {
        sounds.play(Sounds::SND_SPLASH);
        buttons.clear();
    }
    else if (screen == SCREEN_MENU)
    {
        sounds.playMusic(Sounds::MUS_MENU, 45.f, 1.f);
        buildMenu();
    }
    else if (screen == SCREEN_MAP)
    {
        sounds.playMusic(Sounds::MUS_MAP, 45.f, 1.f);
        buildMap();
        // coming back after a win: start the walk to the next mission
        travelActive = travelPending;
        travelPending = false;
        travelTime = 0;
    }
    else if (screen == SCREEN_LEVEL)
    {
        int act = levelAct();
        if (act > 4)
        {
            act = 4;
        }
        sounds.playLevelMusic(act, session->level()->level);
        buildLevel();
    }
    else if (screen == SCREEN_RESULT)
    {
        buildResult();
    }
    else
    {
        sounds.playMusic(Sounds::MUS_MENU, 45.f, 1.f);
        buildHelp();
    }
}

void App::setMessage(const std::string& text, sf::Color color)
{
    message = text;
    messageColor = color;
}

void App::startMission(int index)
{
    if (!levelsLoaded || index < 0 || index >= manager.levelCount())
    {
        return;
    }
    delete session;
    session = new MissionSession(manager.get(index));
    levelIndex = index;
    travelPending = false;
    travelAutoStart = false;
    hintKind = AlgoRunner::MOVE_NONE;
    hintTimer = 0;
    endTimer = 0;
    hoverVertex = -1;
    hoverEdge = -1;
    setMessage("Read the mission on the left, then act on the graph. Run and Step show the algorithm for you.", sf::Color(235, 235, 240));
    setScreen(SCREEN_LEVEL);
}

void App::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::Closed)
    {
        window.close();
    }
    else if (event.type == sf::Event::MouseMoved)
    {
        mouseX = (float)event.mouseMove.x;
        mouseY = (float)event.mouseMove.y;
        int newHover = buttons.hit(mouseX, mouseY);
        if (newHover >= 0 && newHover != hoverId)
        {
            sounds.play(Sounds::SND_HOVER);
        }
        hoverId = newHover;
        hoverCard = -1;
        hoverVertex = -1;
        hoverEdge = -1;
        if (screen == SCREEN_MAP)
        {
            hoverCard = cardAt(mouseX, mouseY);
        }
        else if (screen == SCREEN_LEVEL && session != 0 && !session->isFinished())
        {
            int mask = session->current()->inputMask();
            if ((mask & AlgoRunner::MASK_VERTEX) != 0)
            {
                hoverVertex = renderer.vertexAt(*session->graph(), (float)CANVAS_X, (float)CANVAS_Y, mouseX, mouseY);
            }
            if ((mask & AlgoRunner::MASK_EDGE) != 0 && hoverVertex < 0)
            {
                hoverEdge = renderer.edgeAt(*session->graph(), (float)CANVAS_X, (float)CANVAS_Y, mouseX, mouseY);
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        mouseX = (float)event.mouseButton.x;
        mouseY = (float)event.mouseButton.y;
        handleClick(mouseX, mouseY);
    }
    else if (event.type == sf::Event::KeyPressed)
    {
        handleKey((int)event.key.code);
    }
}

void App::handleClick(float x, float y)
{
    if (screen == SCREEN_SPLASH)
    {
        setScreen(SCREEN_MENU);
        return;
    }
    int id = buttons.hit(x, y);
    if (id >= 0)
    {
        sounds.play(Sounds::SND_CLICK);
        clickButton(id);
        return;
    }
    if (screen == SCREEN_MAP)
    {
        int card = cardAt(x, y);
        if (card >= 0)
        {
            sounds.play(Sounds::SND_CLICK);
            startMission(card);
        }
    }
    else if (screen == SCREEN_LEVEL)
    {
        levelClick(x, y);
    }
}

void App::handleKey(int code)
{
    if (code == sf::Keyboard::M)
    {
        sounds.setMuted(!sounds.isMuted());
        return;
    }
    if (screen == SCREEN_SPLASH)
    {
        setScreen(SCREEN_MENU);
        return;
    }
    if (code == sf::Keyboard::Escape)
    {
        sounds.play(Sounds::SND_BACK);
        if (screen == SCREEN_MENU)
        {
            window.close();
        }
        else if (screen == SCREEN_LEVEL || screen == SCREEN_RESULT)
        {
            setScreen(SCREEN_MAP);
        }
        else
        {
            setScreen(SCREEN_MENU);
        }
        return;
    }
    if (screen == SCREEN_LEVEL && session != 0)
    {
        if (code == sf::Keyboard::Space)
        {
            clickButton(B_STEP);
        }
        else if (code == sf::Keyboard::R)
        {
            clickButton(B_RESTART);
        }
        else if (code == sf::Keyboard::H)
        {
            clickButton(B_HINT);
        }
        else if (code == sf::Keyboard::Return)
        {
            clickButton(B_RUN);
        }
    }
}

void App::update(float dt)
{
    anim.update(dt);
    ui.setClock(anim.time());
    screenTime += dt;
    if (screen == SCREEN_SPLASH)
    {
        if (screenTime > 3.0f)
        {
            setScreen(SCREEN_MENU);
        }
        return;
    }
    if (screen == SCREEN_MAP && travelActive)
    {
        float before = travelTime;
        travelTime += dt;
        // arrival: a little chime when the figure reaches the next mission
        if (before < 0.6f + 2.2f && travelTime >= 0.6f + 2.2f)
        {
            sounds.play(Sounds::SND_CORRECT);
        }
        if (travelTime > 0.6f + 2.2f + 0.8f)
        {
            travelActive = false;
            if (travelAutoStart)
            {
                travelAutoStart = false;
                startMission(travelFrom + 1);
                return;
            }
        }
    }
    if (screen != SCREEN_LEVEL || session == 0)
    {
        return;
    }
    if (hintTimer > 0)
    {
        hintTimer -= dt;
        if (hintTimer <= 0)
        {
            hintKind = AlgoRunner::MOVE_NONE;
        }
    }
    if (anim.stepDue())
    {
        int r = session->step();
        applyResult(r);
        if (r == MissionSession::R_IGNORED)
        {
            anim.stopRun();
            buildLevel();
        }
    }
    if (session->isFinished())
    {
        endTimer -= dt;
        if (endTimer <= 0)
        {
            setScreen(SCREEN_RESULT);
        }
    }
}

void App::draw()
{
    window.clear(sf::Color(20, 20, 30));
    if (screen == SCREEN_SPLASH)
    {
        drawSplash();
    }
    else if (screen == SCREEN_MENU)
    {
        drawMenu();
    }
    else if (screen == SCREEN_MAP)
    {
        drawMap();
    }
    else if (screen == SCREEN_LEVEL)
    {
        drawLevel();
    }
    else if (screen == SCREEN_RESULT)
    {
        drawResult();
    }
    else
    {
        drawHelp();
    }
    if (sounds.isMuted())
    {
        ui.text("Sound off (M)", 1266, 4, 12, sf::Color(220, 200, 120), Ui::FONT_REGULAR, Ui::ALIGN_RIGHT);
    }
}

void App::clickButton(int id)
{
    if (id == B_START)
    {
        setScreen(SCREEN_MAP);
    }
    else if (id == B_HELP)
    {
        setScreen(SCREEN_HELP);
    }
    else if (id == B_QUIT)
    {
        window.close();
    }
    else if (id == B_BACK)
    {
        if (screen == SCREEN_MAP || screen == SCREEN_HELP)
        {
            setScreen(SCREEN_MENU);
        }
        else
        {
            setScreen(SCREEN_MAP);
        }
    }
    else if (id == B_MAP)
    {
        setScreen(SCREEN_MAP);
    }
    else if (id == B_NEXT)
    {
        if (travelPending)
        {
            // show the walk on the map first, then open the next mission
            travelAutoStart = true;
            setScreen(SCREEN_MAP);
        }
        else
        {
            startMission(levelIndex + 1);
        }
    }
    else if (id == B_RETRY)
    {
        startMission(levelIndex);
    }
    else if (id == B_RESET)
    {
        if (!resetArmed)
        {
            resetArmed = true;
            buttons.setLabel(B_RESET, "Click again to reset");
        }
        else
        {
            manager.resetProgress();
            manager.saveProgress(savePath);
            resetArmed = false;
            buildMap();
        }
    }
    else if (session != 0 && screen == SCREEN_LEVEL)
    {
        if (session->isFinished())
        {
            return;
        }
        if (id == B_RUN)
        {
            if (anim.isRunning())
            {
                anim.stopRun();
            }
            else
            {
                anim.startRun();
            }
            buildLevel();
        }
        else if (id == B_STEP)
        {
            anim.stopRun();
            applyResult(session->step());
        }
        else if (id == B_RESTART)
        {
            anim.stopRun();
            session->restart();
            hintKind = AlgoRunner::MOVE_NONE;
            endTimer = 0;
            setMessage("Restarted: the mission is back in its starting state.", sf::Color(235, 235, 240));
            buildLevel();
        }
        else if (id == B_HINT)
        {
            int kind = 0;
            int target = 0;
            std::string text = session->hint(kind, target);
            if (!text.empty())
            {
                hintKind = kind;
                hintId = target;
                hintTimer = 4.0f;
                setMessage("Hint: " + text + "  (costs 1 heat)", sf::Color(255, 226, 150));
                if (session->isFinished())
                {
                    applyResult(MissionSession::R_LOST);
                }
                else
                {
                    buildLevel();
                }
            }
        }
        else if (id == B_ACCEPT)
        {
            anim.stopRun();
            applyResult(session->play(AlgoRunner::MOVE_ACCEPT, 0));
        }
        else if (id == B_REJECT)
        {
            anim.stopRun();
            applyResult(session->play(AlgoRunner::MOVE_REJECT, 0));
        }
        else if (id >= B_ANSWER && id < B_ANSWER + 10)
        {
            anim.stopRun();
            int index = id - B_ANSWER;
            if (index < session->current()->answerCount())
            {
                applyResult(session->play(AlgoRunner::MOVE_ANSWER, session->current()->answerValue(index)));
            }
        }
    }
    else if (session != 0 && screen == SCREEN_RESULT)
    {
        // result buttons are handled above (B_NEXT, B_RETRY, B_MAP)
    }
}

// ------------------------------------------------------------- screenshot helpers

void App::debugScreen(int which)
{
    if (which == SCREEN_LEVEL || which == SCREEN_RESULT)
    {
        return;
    }
    setScreen(which);
}

void App::debugMission(int index, int moves)
{
    startMission(index);
    for (int i = 0; i < moves && !session->isFinished(); i++)
    {
        int kind = AlgoRunner::MOVE_NONE;
        int id = 0;
        session->current()->canonical(kind, id);
        if (kind == AlgoRunner::MOVE_NONE)
        {
            break;
        }
        int r = session->play(kind, id);
        applyResult(r);
    }
    endTimer = 99;
    buildLevel();
}

void App::debugMistake()
{
    if (session == 0 || session->isFinished())
    {
        return;
    }
    const AlgoRunner* r = session->current();
    int mask = r->inputMask();
    const Graph* g = session->graph();
    if ((mask & AlgoRunner::MASK_ACCEPT) != 0)
    {
        int ck = AlgoRunner::MOVE_NONE;
        int ci = 0;
        r->canonical(ck, ci);
        int wrong = (ck == AlgoRunner::MOVE_ACCEPT) ? AlgoRunner::MOVE_REJECT : AlgoRunner::MOVE_ACCEPT;
        applyResult(session->play(wrong, 0));
    }
    else if ((mask & AlgoRunner::MASK_VERTEX) != 0)
    {
        for (int v = 0; v < g->vertexCount(); v++)
        {
            if (!r->isLegal(AlgoRunner::MOVE_VERTEX, v))
            {
                applyResult(session->play(AlgoRunner::MOVE_VERTEX, v));
                break;
            }
        }
    }
    endTimer = 99;
    buildLevel();
}

void App::debugFinish(int index)
{
    startMission(index);
    int guard = 0;
    while (!session->isFinished() && guard < 600)
    {
        int kind = AlgoRunner::MOVE_NONE;
        int id = 0;
        session->current()->canonical(kind, id);
        if (kind == AlgoRunner::MOVE_NONE)
        {
            break;
        }
        applyResult(session->play(kind, id));
        guard++;
    }
    setScreen(SCREEN_RESULT);
}

void App::debugProgress(const int* stars, int count)
{
    for (int i = 0; i < count && i < manager.levelCount(); i++)
    {
        manager.recordResult(i, stars[i]);
    }
    if (screen == SCREEN_MAP)
    {
        buildMap();
    }
}

void App::debugRunFrames(int frames, float dt)
{
    for (int i = 0; i < frames; i++)
    {
        update(dt);
        draw();
        window.display();
    }
}

bool App::debugSaveShot(const std::string& file)
{
    sf::Texture texture;
    texture.create(window.getSize().x, window.getSize().y);
    texture.update(window);
    return texture.copyToImage().saveToFile(file);
}
