#include "SaveManager.h"
#include <cstdio>
#include <cstdlib>

std::string SaveManager::format(const int* stars, int count)
{
    std::string text = "ESCAPE 1\n";
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            text += " ";
        }
        text += std::to_string(stars[i]);
    }
    text += "\n";
    return text;
}

bool SaveManager::parse(const std::string& text, int* stars, int count)
{
    const std::string header = "ESCAPE 1\n";
    if (text.size() < header.size() || text.compare(0, header.size(), header) != 0)
    {
        return false;
    }
    int values[64];
    if (count > 64)
    {
        return false;
    }
    int pos = (int)header.size();
    int total = (int)text.size();
    for (int i = 0; i < count; i++)
    {
        while (pos < total && text[pos] == ' ')
        {
            pos++;
        }
        if (pos >= total || text[pos] < '0' || text[pos] > '3')
        {
            return false;
        }
        values[i] = text[pos] - '0';
        pos++;
        if (pos < total && text[pos] >= '0' && text[pos] <= '9')
        {
            return false;
        }
    }
    for (int i = 0; i < count; i++)
    {
        stars[i] = values[i];
    }
    return true;
}

bool SaveManager::save(const std::string& path, const int* stars, int count)
{
    FILE* file = fopen(path.c_str(), "wb");
    if (file == 0)
    {
        return false;
    }
    std::string text = format(stars, count);
    size_t written = fwrite(text.c_str(), 1, text.size(), file);
    fclose(file);
    return written == text.size();
}

bool SaveManager::load(const std::string& path, int* stars, int count)
{
    FILE* file = fopen(path.c_str(), "rb");
    if (file == 0)
    {
        return false;
    }
    std::string text;
    char buffer[512];
    size_t got = 0;
    while ((got = fread(buffer, 1, sizeof(buffer), file)) > 0)
    {
        text.append(buffer, got);
    }
    fclose(file);
    return parse(text, stars, count);
}
