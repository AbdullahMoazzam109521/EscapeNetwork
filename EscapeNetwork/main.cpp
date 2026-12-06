#include "../src/gui/App.h"
#include <cstdlib>
#include <cstring>
#include <string>

// Normal start:   EscapeNetwork
// Screenshot tool used for the report pictures:
//   EscapeNetwork --shot splash|menu|map|help OUT
//   EscapeNetwork --shot mapdone OUT                       (map with some progress)
//   EscapeNetwork --shot level MISSION MOVES OUT           (MISSION 0..9)
//   EscapeNetwork --shot mistake MISSION MOVES OUT         (one wrong choice first)
//   EscapeNetwork --shot result MISSION OUT                (play a mission to the end)
int main(int argc, char** argv)
{
    App app;
    if (argc >= 4 && std::strcmp(argv[1], "--shot") == 0)
    {
        std::string what = argv[2];
        std::string out = argv[argc - 1];
        if (what == "splash")
        {
            app.debugScreen(App::SCREEN_SPLASH);
            app.debugRunFrames(60, 0.02f);
        }
        else if (what == "menu")
        {
            app.debugScreen(App::SCREEN_MENU);
            app.debugRunFrames(20, 0.02f);
        }
        else if (what == "map")
        {
            app.debugScreen(App::SCREEN_MAP);
            app.debugRunFrames(20, 0.02f);
        }
        else if (what == "mapdone")
        {
            int stars[10] = {3, 3, 2, 3, 1, 0, 0, 0, 0, 0};
            app.debugScreen(App::SCREEN_MAP);
            app.debugProgress(stars, 10);
            app.debugRunFrames(20, 0.02f);
        }
        else if (what == "help")
        {
            app.debugScreen(App::SCREEN_HELP);
            app.debugRunFrames(20, 0.02f);
        }
        else if ((what == "level" || what == "mistake") && argc >= 6)
        {
            app.debugMission(std::atoi(argv[3]), std::atoi(argv[4]));
            if (what == "mistake")
            {
                app.debugMistake();
            }
            app.debugRunFrames(8, 0.02f);
        }
        else if (what == "result" && argc >= 5)
        {
            app.debugFinish(std::atoi(argv[3]));
            app.debugRunFrames(20, 0.02f);
        }
        app.debugSaveShot(out);
        return 0;
    }
    app.run();
    return 0;
}
