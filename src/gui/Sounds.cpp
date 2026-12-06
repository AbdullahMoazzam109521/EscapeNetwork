#include "Sounds.h"

Sounds::Sounds()
{
    currentTrack = MUS_NONE;
    musicVolume = 50.0f;
    muted = false;
    for (int i = 0; i < SND_COUNT; i++)
    {
        loaded[i] = false;
    }
}

void Sounds::load(const std::string& soundFolder)
{
    folder = soundFolder;

    std::string names[SND_COUNT];
    names[SND_CLICK] = "click.wav";
    names[SND_HOVER] = "hover.wav";
    names[SND_BACK] = "back.wav";
    names[SND_CORRECT] = "correct.wav";
    names[SND_WRONG] = "wrong.wav";
    names[SND_ALARM] = "alarm.wav";
    names[SND_WIN] = "win.wav";
    names[SND_ROTATE] = "rotate.wav";
    names[SND_SPLASH] = "splash.wav";

    for (int i = 0; i < SND_COUNT; i++)
    {
        if (buffers[i].loadFromFile(folder + "/" + names[i]))
        {
            sounds[i].setBuffer(buffers[i]);
            loaded[i] = true;
        }
    }

    // quiet small sounds, loud alarm
    sounds[SND_HOVER].setVolume(45.0f);
    sounds[SND_CLICK].setVolume(80.0f);
    sounds[SND_ALARM].setVolume(100.0f);
    sounds[SND_CORRECT].setVolume(85.0f);
    sounds[SND_SPLASH].setVolume(100.0f);
}

void Sounds::play(int id)
{
    if (muted)
    {
        return;
    }
    if (id < 0 || id >= SND_COUNT || !loaded[id])
    {
        return;
    }
    sounds[id].play();
}

void Sounds::playMusic(int track, float volume, float pitch)
{
    if (track < 0 || track >= MUS_COUNT)
    {
        return;
    }
    musicVolume = volume;
    if (track != currentTrack || music.getStatus() != sf::SoundSource::Playing)
    {
        std::string names[MUS_COUNT];
        names[MUS_MENU] = "music_menu.wav";
        names[MUS_MAP] = "music_map.wav";
        names[MUS_ACT1] = "music_act1.wav";
        names[MUS_ACT2] = "music_act2.wav";
        names[MUS_ACT3] = "music_act3.wav";
        names[MUS_ACT4] = "music_act4.wav";

        music.stop();
        if (!music.openFromFile(folder + "/" + names[track]))
        {
            currentTrack = MUS_NONE;
            return;
        }
        music.setLoop(true);
        currentTrack = track;
        music.play();
    }
    music.setVolume(muted ? 0.0f : musicVolume);
    music.setPitch(pitch);
}

void Sounds::playLevelMusic(int act, int level)
{
    if (act < 1)
    {
        act = 1;
    }
    if (act > 4)
    {
        act = 4;
    }
    if (level < 1)
    {
        level = 1;
    }
    if (level > 5)
    {
        level = 5;
    }

    // 0 for Act 1 Level 1 ... 19 for Act 4 Level 5
    int step = (act - 1) * 5 + (level - 1);
    float volume = 30.0f + step * 3.0f;       // 30 .. 87
    float pitch = 1.0f + step * 0.004f;       // 1.00 .. 1.076 (slightly faster)
    playMusic(MUS_ACT1 + act - 1, volume, pitch);
}

void Sounds::stopMusic()
{
    music.stop();
    currentTrack = MUS_NONE;
}

void Sounds::setMuted(bool value)
{
    muted = value;
    music.setVolume(muted ? 0.0f : musicVolume);
}

bool Sounds::isMuted() const
{
    return muted;
}
