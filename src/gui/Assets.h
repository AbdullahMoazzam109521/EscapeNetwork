#pragma once
#include <string>
#include <SFML/Graphics.hpp>

// Loads the fonts and the background pictures once. The project folder is found by looking
// for assets/fonts next to the program or one or two folders above it, so the game runs from
// Visual Studio (working directory = solution folder) and from a build folder.
class Assets
{
public:
    static const int ACT_COUNT = 5;
    static const int LEVELS_PER_ACT = 2;
    static const int LEVEL_COUNT = 10;      // two missions in each of the five acts

private:
    std::string root;
    sf::Font regular;
    sf::Font bold;
    sf::Font serif;
    bool fontsOk;

    sf::Texture levelPictures[LEVEL_COUNT];
    bool levelTried[LEVEL_COUNT];
    bool levelOk[LEVEL_COUNT];
    sf::Texture splashPicture;
    bool splashTried;
    bool splashOk;
    sf::Texture mapPicture;
    bool mapTried;
    bool mapOk;

    bool fileExists(const std::string& path) const;
    void findRoot();
    bool loadPicture(sf::Texture& texture, const std::string& relative);

public:
    Assets();

    const std::string& getRoot() const;
    std::string path(const std::string& relative) const;
    bool fontsLoaded() const;
    const sf::Font& getRegular() const;
    const sf::Font& getBold() const;
    const sf::Font& getSerif() const;

    // Background of one mission: assets/backgrounds/act_<act>_level_<level>.jpg (act 1..5, level 1..2).
    // Returns 0 when the picture is missing (the screens then use a plain colour).
    const sf::Texture* getLevelBackground(int act, int level);
    // Splash picture: assets/backgrounds/splash.jpg (splash_.jpg is accepted too). 0 when missing.
    const sf::Texture* getSplashPicture();
    // Campaign map picture: assets/backgrounds/map.jpg. Also used behind the menu and instructions.
    const sf::Texture* getMapPicture();
};
