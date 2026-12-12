#pragma once

#include "audio.h"

// Backend interfaces used by the game's music and effects controller.
class AudioMixer {
public:
    void clearEffects();
    void openStream(const char *path, MusicStream **stream);
    int setEffectsLevel(int level);
    int setMusicLevel(int level);
};

class MusicStream {
public:
    void release();
    int play(bool repeat);
    int pause();
    int resume();
    int stop();
    bool finished();
    bool stopped();
};

class SoundEffect {
public:
    void stop();
    void play(bool loop, int flags);
    void setSpatial(bool enabled);
    void setLevel(int level);
    void setPan(int pan);
    void fade(int milliseconds);
    SoundBank *bank();
    bool playing();
};

class SoundBank {
public:
    void getSound(SoundEffect **out, int sample, int flags);
    void open(const char *folder, const char *language, MediaArchive *archive,
              const char *samples, const char *index);
    void close();
    bool ready();
};
