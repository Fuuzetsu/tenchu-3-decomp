#pragma once

#include "audio_files.h"
#include "math_api.h"

enum { MaxVolume = 0x3fff };

enum MusicState {
    MusicIdle = 1,
    MusicLoading = 2,
    MusicPaused = 4,
    MusicFading = 5,
    MusicPlaying = 6,
    MusicStopped = 10
};

class AudioMixer;
class AudioScene;

struct AudioEnvironment {
    int room, roomHF;
    float rolloff, decayTime, decayHFRatio;
    int reflections;
    float reflectionsDelay;
    int reverb;
    float reverbDelay, diffusion, density, hfReference;
};
class MusicStream;
class SoundEffect;
class SoundBank;

enum { EffectChannels = 48 };

struct EffectSlot {
    SoundEffect *sound;
    unsigned short id, channel;
    EffectSlot();
    bool active();
    void stop();
};

// Created at 0x2bf5e0. The music section maintains one active WMA stream.
struct GameAudio {
    AudioMixer *mixer;
    AudioScene *scene;
    ApiVector3 listenerPosition, listenerFront;
    int listener;
    EffectSlot effects[EffectChannels];
    int nextSlot;
    AudioPath mediaRoot;
    int effectsLevel;
    bool distanceOnly;
    SoundBank *commonBank, *sceneBank;
    int cut, stage, character;
    SoundBank *stageBank;
    unsigned char stageIndex;
    unsigned short *stageMap;
    SoundBank *playerBanks[2];
    int playerBankIndex, player;
    int track;
    TrackCache tracks;
    MusicStream *stream;
    int musicState, loadState;
    bool loop, fading;
    unsigned char unknown21e[2];
    int musicLevel, fadeAmount, fadeStep;
    MediaArchive *musicFiles, *voiceFiles, *mapFiles;
    AudioPath path;
    AudioEnvironment environment;

    GameAudio();
    void *soundDevice();
    AudioMixer *getMixer();
    void update();
    int listenerMode();
    void setListener(int value);
    void setDistanceOnly(bool value);
    const ApiVector3 &getListenerPosition();
    void moveListener(const ApiVector3 &position);
    void turnListener(const ApiVector3 &front, const ApiVector3 &up);
    void setListenerPosition(const ApiVector3 &position);
    void setListenerOrientation(const ApiVector3 &front, const ApiVector3 &up);
    void setEnvironment(const AudioEnvironment &settings);

    bool setEffectsVolume(unsigned short volume);
    void clearBankCache();
    void clearBankDirectory(const char *directory);
    void closeStageBank();
    void closeSceneBank();
    void closePlayerBanks();
    void loadCommonBank();
    void loadStageBank(int stage, int character, int variant, int language);
    void loadSceneBank(int cut, int stage, int character, int language);
    void loadPlayerBank(int character, int player, int language);
    bool stageBankReady();
    bool sceneBankReady();
    bool playerBankReady();
    bool findFreeSlot(int *slot);
    bool findChannel(int channel, int *slot);
    SoundBank *selectBank(unsigned short id, unsigned short *mapped);
    int sampleIndex(int id);
    SoundEffect *startEffect(unsigned short id, bool loop, bool spatial);
    SoundEffect *startChannel(unsigned short id, int channel, bool loop, bool spatial);
    SoundEffect *startAt(unsigned short id, float x, float y, float z, bool loop, bool spatial);
    bool stopEffect(unsigned short id);
    bool stopChannel(int channel);
    void stopBank(SoundBank *bank);
    void clearEffects();
    int fadeEffects(int rate);

    int initMusic();
    int openTrack(unsigned short id);
    int pollTrack();
    int closeTrack();
    int playTrack();
    int pauseTrack();
    int resumeTrack();
    int stopTrack();
    int fadeTrack(int step);
    void updateTrack();
    void updateEffects();
    bool setMusicVolume(unsigned short volume);
    int getMusicState();
    int currentTrack();
    void setLoop(bool repeat);
};

extern GameAudio *gameAudio;

void initAudio();
void updateAudio();
int initMusic();
int loadMusic(unsigned short track);
int loadLoopingMusic(unsigned short track);
int closeMusic();
int fadeMusic(unsigned short rate);
int playMusic(unsigned short track);
int resumeMusic();
int pauseMusic();
unsigned short volumeSetting(signed char percent);
void limitMusicVolume(unsigned short left, unsigned short right);
int setMusicVolume(unsigned short left, unsigned short right);
void setEffectsVolume(unsigned short left, unsigned short right);
int channelAttenuation(unsigned short value);
int musicState();

void recordEffect(unsigned short id, unsigned source);
int playEffect(unsigned short id, unsigned char source);
void playPositionSound(unsigned short sound, const struct Vec4 *position);
int playStereoEffect(unsigned short id, unsigned short left, unsigned short right, unsigned char source);
int stopEffect(unsigned short id);
int playOnChannel(unsigned short id, unsigned char channel);
int stopChannel(unsigned char channel);
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right);
int playFixedEffect(unsigned short id, unsigned short channel, unsigned short left, unsigned short right);
int loopChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right);
void resetEffects();
void loadStageSounds(int stage);
void loadCharacterSounds(int stage, int character);
void loadStageVariant(int stage, int character, int variant);
int stageSoundsReady();
void loadSceneSounds(int cut, int stage, int character);
int sceneSoundsReady();
void closeSceneSounds();
void loadPlayerSounds(int character, int player);
int playerSoundsReady();
