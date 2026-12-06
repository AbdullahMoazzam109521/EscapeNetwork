#pragma once
#include <string>

// Saves and loads the best stars of every mission in a small text file.
// Format: first line "ESCAPE 1", second line: one number 0..3 per mission.
class SaveManager
{
public:
    static bool save(const std::string& path, const int* stars, int count);
    // Fills stars only when the whole file is valid; otherwise returns false and leaves it alone.
    static bool load(const std::string& path, int* stars, int count);
    // the same, from text already in memory (used by the tests)
    static bool parse(const std::string& text, int* stars, int count);
    static std::string format(const int* stars, int count);
};
