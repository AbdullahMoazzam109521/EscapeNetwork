#pragma once
#include <string>
#include "LevelData.h"

// Loads the ten predefined missions (graphs, instructions) from a text file and remembers
// the best stars the player earned on each of them.
class LevelManager
{
public:
    static const int ACT_COUNT = 5;
    static const int LEVELS_PER_ACT = 2;
    static const int LEVEL_COUNT = 10;

private:
    LevelData levels[LEVEL_COUNT];
    bool loaded[LEVEL_COUNT];
    int bestStars[LEVEL_COUNT];
    int loadedCount;
    std::string errorText;

    static int splitWords(const std::string& line, std::string* words, int maxWords);
    static std::string restAfterFirstWord(const std::string& line);
    static std::string trim(const std::string& text);
    bool fail(int lineNumber, const std::string& message);
    bool checkLevel(const LevelData& data, int index);
    bool checkReference(const LevelData& data, const std::string& where);
    bool expectEqual(const LevelData& data, int round, const std::string& name, int actual, const std::string& where);

public:
    LevelManager();

    // Returns true when all ten levels were read and checked. The reason is in getError().
    bool load(const std::string& path);
    const std::string& getError() const;
    int levelCount() const;
    const LevelData* get(int index) const;
    static int indexOf(int act, int level);
    static std::string actName(int act);

    int getStars(int index) const;
    // keeps the best result; returns true when the stars improved
    bool recordResult(int index, int stars);
    int totalStars() const;
    int clearedCount() const;
    void resetProgress();
    bool isCleared(int index) const;

    bool saveProgress(const std::string& path) const;
    bool loadProgress(const std::string& path);
};
