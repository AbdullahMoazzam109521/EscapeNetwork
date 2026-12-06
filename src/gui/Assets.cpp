#include "Assets.h"
#include <cstdio>

Assets::Assets()
{
    fontsOk = false;
    splashTried = false;
    splashOk = false;
    mapTried = false;
    mapOk = false;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        levelTried[i] = false;
        levelOk[i] = false;
    }
    findRoot();
    bool a = regular.loadFromFile(path("assets/fonts/DejaVuSans.ttf"));
    bool b = bold.loadFromFile(path("assets/fonts/DejaVuSans-Bold.ttf"));
    bool c = serif.loadFromFile(path("assets/fonts/DejaVuSerif-Bold.ttf"));
    fontsOk = a && b && c;
}

bool Assets::fileExists(const std::string& file) const
{
    FILE* f = fopen(file.c_str(), "rb");
    if (f == 0)
    {
        return false;
    }
    fclose(f);
    return true;
}

void Assets::findRoot()
{
    std::string tries[4] = {"", "../", "../../", "../../../"};
    root = "";
    for (int i = 0; i < 4; i++)
    {
        if (fileExists(tries[i] + "assets/fonts/DejaVuSans.ttf"))
        {
            root = tries[i];
            return;
        }
    }
}

const std::string& Assets::getRoot() const
{
    return root;
}

std::string Assets::path(const std::string& relative) const
{
    return root + relative;
}

bool Assets::fontsLoaded() const
{
    return fontsOk;
}

const sf::Font& Assets::getRegular() const
{
    return regular;
}

const sf::Font& Assets::getBold() const
{
    return bold;
}

const sf::Font& Assets::getSerif() const
{
    return serif;
}

bool Assets::loadPicture(sf::Texture& texture, const std::string& relative)
{
    if (!texture.loadFromFile(path(relative)))
    {
        return false;
    }
    texture.setSmooth(true);
    return true;
}

const sf::Texture* Assets::getLevelBackground(int act, int level)
{
    if (act < 1 || act > ACT_COUNT || level < 1 || level > LEVELS_PER_ACT)
    {
        return 0;
    }
    int i = (act - 1) * LEVELS_PER_ACT + (level - 1);
    if (!levelTried[i])
    {
        levelTried[i] = true;
        std::string file = "assets/backgrounds/act_" + std::to_string(act) + "_level_" + std::to_string(level) + ".jpg";
        levelOk[i] = loadPicture(levelPictures[i], file);
    }
    if (!levelOk[i])
    {
        return 0;
    }
    return &levelPictures[i];
}

const sf::Texture* Assets::getSplashPicture()
{
    if (!splashTried)
    {
        splashTried = true;
        splashOk = loadPicture(splashPicture, "assets/backgrounds/splash.jpg");
        if (!splashOk)
        {
            splashOk = loadPicture(splashPicture, "assets/backgrounds/splash_.jpg");
        }
    }
    if (!splashOk)
    {
        return 0;
    }
    return &splashPicture;
}

const sf::Texture* Assets::getMapPicture()
{
    if (!mapTried)
    {
        mapTried = true;
        mapOk = loadPicture(mapPicture, "assets/backgrounds/map.jpg");
    }
    if (!mapOk)
    {
        return 0;
    }
    return &mapPicture;
}
