#pragma once
#include <string>
#include <SFML/Audio.hpp>

// All sound effects and background music. Needs the files in assets/sounds/.
// A missing file never crashes the game: that sound is simply silent.
class Sounds
{
public:
    // sound effects
    static const int SND_CLICK = 0;
    static const int SND_HOVER = 1;
    static const int SND_BACK = 2;
    static const int SND_CORRECT = 3;
    static const int SND_WRONG = 4;
    static const int SND_ALARM = 5;
    static const int SND_WIN = 6;
    static const int SND_ROTATE = 7;
    static const int SND_SPLASH = 8;
    static const int SND_COUNT = 9;

    // music tracks
    static const int MUS_NONE = -1;
    static const int MUS_MENU = 0;
    static const int MUS_MAP = 1;
    static const int MUS_ACT1 = 2;
    static const int MUS_ACT2 = 3;
    static const int MUS_ACT3 = 4;
    static const int MUS_ACT4 = 5;
    static const int MUS_COUNT = 6;

private:
    sf::SoundBuffer buffers[SND_COUNT];
    sf::Sound sounds[SND_COUNT];
    bool loaded[SND_COUNT];

    sf::Music music;
    std::string folder;
    int currentTrack;
    float musicVolume;
    bool muted;

    // sf::Sound keeps a pointer to its buffer, so this class must not be copied.
    Sounds(const Sounds& other);
    Sounds& operator=(const Sounds& other);

public:
    Sounds();

    void load(const std::string& soundFolder);

    void play(int id);

    // volume 0..100, pitch 1.0 = normal. The same track is not restarted.
    void playMusic(int track, float volume, float pitch);
    // harder music for later levels: act 1..4, level 1..5
    void playLevelMusic(int act, int level);
    void stopMusic();

    void setMuted(bool value);
    bool isMuted() const;
};
