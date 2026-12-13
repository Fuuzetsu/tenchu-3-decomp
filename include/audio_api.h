#pragma once

#include "audio.h"
#include "audio_sample.h"
#include "mixer_lists.h"

// Backend interfaces used by the game's music and effects controller.
struct AudioLock {
    unsigned section[7];
    AudioLock();
    ~AudioLock();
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
    int masterLevel, effectsLevel, musicLevel, unknown44;

    EffectMap activeEffects, retiringEffects;
    MusicQueue activeMusic, retiringMusic;
    void *unknown88;
    unsigned char *storage;
    FreeSoundSlots freeSlots;

    int createBank(SoundBank **out);
    int createScene(AudioScene **out);
    void service();
    int combinedEffectsLevel();
    int combinedMusicLevel();

    void lock();
    void unlock();
    void *device();
    void markChanged();
    void setEnvironment(const AudioEnvironment *settings);
    void update();
    bool usesBank(SoundBank *bank);
    int stopBank(SoundBank *bank);
    int createEffect(SoundBank *bank, AudioSample *sample, AudioScene *scene, SoundEffect **out);
    int retireStream(MusicStream *stream);
    int retireEffect(SoundEffect *sound);
    void clearEffects();
    int openStream(const char *path, MusicStream **stream);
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
    enum { PacketCount = 8, PacketSize = 8192 };
    AudioMixer *mixer;
    struct MusicDecoder *decoder;
    SoundStream *output;
    unsigned char packets[PacketCount][PacketSize];
    unsigned status[PacketCount];
    unsigned decoderStatus;
    bool repeat, playing, paused, endOfFile, stopFlag, endFlag;
    int level, mixerLevel, pitch;
    AudioLock guard;

    MusicStream(AudioMixer *owner);
    ~MusicStream();
    int open(const char *path);
    int createOutput();
    bool canRelease();
    int findAvailable(unsigned *index);
    int decode(unsigned index);
    int submit(unsigned index);
    int update();
    int setPitch(int value);
    int setMixerLevel(int value);
    int applyLevel();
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
    AudioSample *sample;
    AudioScene *scene;
    SoundStream *buffer;
    unsigned offset;
    bool repeat, playFlag, endOfSample, autoRelease, fading;
    int fadeTime;
    unsigned fadeStart;
    int level, mixerLevel, fadeLevel;
    int startGrace, stopGrace;
    bool stereo, spatial;
    unsigned chunkSize, slotCount;
    unsigned char *data;
    SampleSlot *slots;
    SampleQueue ready;
    AudioLock guard;

    void lock();
    void unlock();
    int applyLevel();
#ifdef __GNUC__
    SoundEffect() = default;  // Host tests can also supply an unbound effect.
#endif
    SoundEffect(SoundBank *bank, AudioSample *sample, AudioMixer *owner, AudioScene *scene,
                unsigned char *memory, unsigned packetSize, unsigned packets);
    SoundEffect(SoundBank *bank, AudioSample *sample, AudioMixer *owner, unsigned char *memory,
                unsigned packetSize, unsigned packets);
    ~SoundEffect();
    void init(SoundBank *bank, AudioSample *sample, AudioMixer *owner, AudioScene *scene,
              unsigned char *memory, unsigned packetSize, unsigned packets);
    int setPitch(int pitch);
    int setMixerLevel(int value);
    int setFadeLevel(int value);
    int requestStop();

    void setPosition(float x, float y, float z);
    int setMinDistance(float distance);
    int setMaxDistance(float distance);
    int setRolloff(float factor);
    void stop();
    int play(bool loop, bool automatic);
    int createStream(unsigned flags);
    int findAvailable(unsigned *index);
    int queueRead(unsigned index);
    int sendPacket(unsigned index, bool last);
    bool canRelease();
    int update();
    int setSpatial(bool enabled);
    void setLevel(int level);
    int setPan(int pan);
    bool fade(int milliseconds);
    SoundBank *bank();
    bool playing();
};

void __stdcall soundCallback(void *context, unsigned event, unsigned status);

struct SampleIterator {
    AudioSample **item;
    SampleIterator(AudioSample **entry);
    SampleIterator &operator++();
    AudioSample *&operator*() const;
    bool operator!=(const SampleIterator &other) const;
};

struct SampleList {
    unsigned char storage[16];
    SampleList();
    ~SampleList();
    SampleIterator begin();
    SampleIterator end();
    AudioSample *&operator[](unsigned index);
    void push_back(AudioSample *const &sample);
    void clear();
};

class SoundBank {
public:
    AudioMixer *mixer;
    SampleList samples;
    unsigned char *preload;
    SampleHeader *headers;
    unsigned count, alignment;
    int stream;
    MediaArchive *files;
    int step;
    AudioPath archiveDir, preloadName, tailName, cacheDir;

    SoundBank(AudioMixer *owner = 0);
    int getSound(SoundEffect **out, unsigned sample, AudioScene *scene);
    int open(const char *folder, const char *language, MediaArchive *archive,
              const char *preload, const char *tail);
    int close();
    bool ready();
};
