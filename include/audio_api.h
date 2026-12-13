#pragma once

#include "audio.h"

// Backend interfaces used by the game's music and effects controller.
struct AudioLock {
    unsigned section[7];
    AudioLock();
    void enter();
    void leave();
};

struct MixLevel {
    int channel, volume;
};

struct MixBins {
    unsigned count;
    MixLevel *levels;
};

class AudioMixer {
public:
    unsigned char unknown00[4];
    AudioLock guard;
    unsigned char unknown20[0x10];
    void *soundDevice;
    unsigned char unknown34[2];
    bool pendingChanges;

    void lock();
    void unlock();
    void *device();
    void markChanged();
    void setEnvironment(const AudioEnvironment *settings);
    void clearEffects();
    void openStream(const char *path, MusicStream **stream);
    int setEffectsLevel(int level);
    int setMusicLevel(int level);
};

class AudioScene {
public:
    AudioMixer *mixer;
    ApiVector3 position, front, up;
    bool changed;
    ApiMatrix transform;

    AudioScene(AudioMixer *owner);
    void setPosition(float x, float y, float z);
    void setOrientation(float x, float y, float z, float upX, float upY, float upZ);
};

class MusicStream {
public:
    unsigned char unknown00[0x10034];
    bool stopFlag, endFlag;
    unsigned char unknown10036[14];
    AudioLock guard;

    void lock();
    void unlock();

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
    AudioMixer *mixer;
    void *device;
    SoundBank *owner;
    void *sample;
    AudioScene *scene;
    void *buffer;
    int unknown18;
    bool started, playFlag, repeat, unknown1f, fading;
    int fadeTime;
    unsigned fadeStart;
    int level, mixerLevel, fadeLevel;
    int startGrace, stopGrace;
    bool stereo, spatial;
    unsigned char unknown44[0x24];
    AudioLock guard;

    void lock();
    void unlock();
    int applyLevel();
    int setFadeLevel(int value);
    int requestStop();

    void setPosition(float x, float y, float z);
    int setMinDistance(float distance);
    int setMaxDistance(float distance);
    int setRolloff(float factor);
    void stop();
    void play(bool loop, int flags);
    int setSpatial(bool enabled);
    void setLevel(int level);
    int setPan(int pan);
    bool fade(int milliseconds);
    SoundBank *bank();
    bool playing();
};

void __stdcall soundCallback(void *context, unsigned event, unsigned status);

class SoundBank {
public:
    int getSound(SoundEffect **out, unsigned sample, AudioScene *scene);
    void open(const char *folder, const char *language, MediaArchive *archive,
              const char *samples, const char *index);
    void close();
    bool ready();
};
