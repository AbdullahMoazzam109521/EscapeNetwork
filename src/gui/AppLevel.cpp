#include "App.h"
#include <cmath>

int App::levelAct() const
{
    if (session == 0)
    {
        return 1;
    }
    return session->level()->act;
}

ThemeColors App::levelTheme() const
{
    return Theme::get(levelAct());
}

void App::buildLevel()
{
    buttons.clear();
    if (session == 0)
    {
        return;
    }
    bool over = session->isFinished();
    buttons.add(B_RUN, anim.isRunning() ? "Pause" : "Run", 14, 528, 120, 42);
    buttons.add(B_STEP, "Step", 142, 528, 110, 42);
    buttons.add(B_RESTART, "Restart", 260, 528, 120, 42);
    buttons.add(B_HINT, "Hint (+1 heat)", 388, 528, 170, 42);
    buttons.add(B_BACK, "Campaign map", 1090, 528, 176, 42);
    buttons.setEnabled(B_RUN, !over);
    buttons.setEnabled(B_STEP, !over);
    buttons.setEnabled(B_HINT, !over);

    const AlgoRunner* r = session->current();
    int mask = r->inputMask();
    float x = 14;
    if ((mask & AlgoRunner::MASK_ACCEPT) != 0)
    {
        buttons.add(B_ACCEPT, "Accept", x, 576, 150, 42);
        buttons.add(B_REJECT, "Reject", x + 158, 576, 150, 42);
        x += 330;
    }
    if ((mask & AlgoRunner::MASK_ANSWER) != 0)
    {
        int n = r->answerCount();
        if (n > 5)
        {
            n = 5;
        }
        float w = 205;
        if (n > 4)
        {
            w = 190;
        }
        for (int i = 0; i < n; i++)
        {
            buttons.add(B_ANSWER + i, r->answerLabel(i), x + i * (w + 8), 576, w, 42);
        }
    }
    if (over)
    {
        for (int i = 0; i < buttons.getCount(); i++)
        {
            int id = buttons.getId(i);
            if (id == B_ACCEPT || id == B_REJECT || id >= B_ANSWER)
            {
                buttons.setEnabled(id, false);
            }
        }
    }
    if (hintKind == AlgoRunner::MOVE_ACCEPT)
    {
        buttons.setGlow(B_ACCEPT, true);
    }
    else if (hintKind == AlgoRunner::MOVE_REJECT)
    {
        buttons.setGlow(B_REJECT, true);
    }
    else if (hintKind == AlgoRunner::MOVE_ANSWER)
    {
        for (int i = 0; i < r->answerCount() && i < 5; i++)
        {
            if (r->answerValue(i) == hintId)
            {
                buttons.setGlow(B_ANSWER + i, true);
            }
        }
    }
}

void App::levelClick(float x, float y)
{
    if (session == 0 || session->isFinished())
    {
        return;
    }
    int mask = session->current()->inputMask();
    const Graph* g = session->graph();
    int v = -1;
    int e = -1;
    if ((mask & AlgoRunner::MASK_VERTEX) != 0)
    {
        v = renderer.vertexAt(*g, (float)CANVAS_X, (float)CANVAS_Y, x, y);
    }
    if (v >= 0)
    {
        anim.stopRun();
        applyResult(session->play(AlgoRunner::MOVE_VERTEX, v));
        return;
    }
    if ((mask & AlgoRunner::MASK_EDGE) != 0)
    {
        e = renderer.edgeAt(*g, (float)CANVAS_X, (float)CANVAS_Y, x, y);
    }
    if (e >= 0)
    {
        anim.stopRun();
        applyResult(session->play(AlgoRunner::MOVE_EDGE, e));
    }
}

void App::applyResult(int result)
{
    hintKind = AlgoRunner::MOVE_NONE;
    if (result == MissionSession::R_OK)
    {
        sounds.play(Sounds::SND_CORRECT);
        setMessage(session->current()->lastNote(), sf::Color(170, 240, 190));
        anim.flash(sf::Color(70, 200, 110, 70), 0.4f);
    }
    else if (result == MissionSession::R_MISTAKE)
    {
        sounds.play(Sounds::SND_WRONG);
        setMessage("Not correct here. +1 heat. " + session->current()->prompt(), sf::Color(255, 150, 140));
        anim.flash(sf::Color(235, 80, 70, 90), 0.5f);
        anim.shake(0.45f);
    }
    else if (result == MissionSession::R_STAGE)
    {
        sounds.play(Sounds::SND_WIN);
        anim.stopRun();
        setMessage("Stage complete and validated. Next: " + session->current()->title(), sf::Color(255, 226, 150));
        anim.flash(sf::Color(255, 205, 60, 80), 0.6f);
    }
    else if (result == MissionSession::R_WON)
    {
        sounds.play(Sounds::SND_WIN);
        anim.stopRun();
        // the map walks the figure on to the next mission
        bool wasFrontier = (levelIndex + 1 < manager.levelCount());
        travelPending = wasFrontier;
        travelFrom = levelIndex;
        manager.recordResult(levelIndex, session->stars());
        manager.saveProgress(savePath);
        setMessage("Mission complete! The route is clear.", sf::Color(170, 240, 190));
        endTimer = 1.6f;
    }
    else if (result == MissionSession::R_LOST)
    {
        sounds.play(Sounds::SND_ALARM);
        anim.stopRun();
        anim.shake(0.6f);
        setMessage("ALARM! " + session->failure(), sf::Color(255, 150, 140));
        endTimer = 1.6f;
    }
    buildLevel();
}

void App::drawHeat(float x, float y, float w)
{
    int heat = session->heat();
    int cap = session->capacity();
    float fraction = (cap > 0) ? (float)heat / (float)cap : 1.f;
    sf::Color fill(80, 200, 110);
    if (fraction > 0.85f)
    {
        fill = sf::Color(235, 80, 70);
    }
    else if (fraction > 0.5f)
    {
        fill = sf::Color(255, 190, 60);
    }
    ui.text("HEAT  " + std::to_string(heat) + " / " + std::to_string(cap), x, y, 16, sf::Color(250, 240, 220), Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    ui.gauge(x, y + 24, w, 16, fraction, fill, sf::Color(20, 20, 30, 200), sf::Color(240, 220, 160));
    // tick marks: one per heat point when the budget is small
    if (cap <= 12)
    {
        for (int i = 1; i < cap; i++)
        {
            float tx = x + w * (float)i / (float)cap;
            ui.line(tx, y + 24, tx, y + 40, 1, sf::Color(240, 220, 160, 150));
        }
    }
    ui.text("Mistakes " + std::to_string(session->mistakes()) + "   Moves " + std::to_string(session->moves()), x, y + 44, 13, sf::Color(235, 230, 215), Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
}

void App::drawLevel()
{
    if (session == 0)
    {
        return;
    }
    const LevelData* data = session->level();
    ThemeColors theme = levelTheme();
    ui.background(assets.getLevelBackground(data->act, data->level), 110);

    // top bar
    ui.rect(0, 0, 1280, 66, sf::Color(0, 0, 0, 175), sf::Color::Transparent, 0);
    ui.text("Mission " + std::to_string(data->act) + "." + std::to_string(data->level) + "  " + data->title, 18, 6, 26, theme.hudTitle, Ui::FONT_SERIF, Ui::ALIGN_LEFT);
    ui.text(data->topic, 18, 40, 14, sf::Color(235, 230, 215), Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    std::string stageText = "Stage " + std::to_string(session->stageNumber()) + " / " + std::to_string(session->stageCount()) + ": " + session->stageName();
    if (session->roundCount() > 1)
    {
        stageText += "   (round " + std::to_string(session->roundNumber()) + " / " + std::to_string(session->roundCount()) + ")";
    }
    ui.text(stageText, 620, 10, 15, theme.hudAccent, Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    ui.text(session->usedAssist() ? "Assisted play: 1 star at most" : "Unassisted: up to 3 stars", 620, 36, 13, sf::Color(235, 230, 215), Ui::FONT_REGULAR, Ui::ALIGN_LEFT);
    drawHeat(1010, 4, 240);

    // mission panel
    ui.panel(14, 74, 300, 440, theme);
    ui.text("Mission", 26, 82, 18, theme.title, Ui::FONT_SERIF, Ui::ALIGN_LEFT);
    ui.line(24, 108, 304, 108, 1, theme.panelEdge);
    int used = ui.wrap(data->mission, 26, 116, 276, 14, theme.text, Ui::FONT_REGULAR, 19);
    float tipY = 116 + used * 19 + 12;
    ui.text("Tip", 26, tipY, 15, theme.title, Ui::FONT_BOLD, Ui::ALIGN_LEFT);
    ui.wrap(data->hint, 26, tipY + 22, 276, 13, theme.text, Ui::FONT_REGULAR, 17);

    // canvas
    float shake = anim.shakeOffset();
    ui.roundRect((float)CANVAS_X, (float)CANVAS_Y, (float)CANVAS_W, (float)CANVAS_H, 10, sf::Color(12, 14, 26, 228), theme.panelEdge, 3);
    renderer.draw(*session->graph(), session->current(), (float)CANVAS_X + shake, (float)CANVAS_Y, theme, hoverVertex, hoverEdge, hintKind, hintId, anim.time());
    sf::Color flash = anim.flashNow();
    if (flash.a > 0)
    {
        ui.roundRect((float)CANVAS_X, (float)CANVAS_Y, (float)CANVAS_W, (float)CANVAS_H, 10, flash, sf::Color::Transparent, 0);
    }

    statePanel.draw(ui, session->current(), 1040, 74, 228, 440, theme);

    // controls and messages
    ui.drawButtons(buttons, theme, hoverId);
    ui.roundRect(14, 626, 1252, 62, 10, sf::Color(12, 14, 26, 238), theme.panelEdge, 3);
    ui.wrap(session->current()->prompt(), 26, 631, 1228, 15, theme.hudTitle, Ui::FONT_BOLD, 19);
    ui.wrap(message, 26, 654, 1228, 14, messageColor, Ui::FONT_REGULAR, 18);
    renderer.drawLegendStrip(14, 694, 1252);
}
