#include "audio_api.h"
#include "save.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern "C" int __stdcall setDistanceFactor(void *device, float scale, unsigned apply);
extern const float soundDistanceFactor;

GameAudio::GameAudio()
    : mixer(0), scene(0), listenerPosition(0, 0, 0), listener(0),
      effectsLevel(0), distanceOnly(false), commonBank(0), sceneBank(0),
      cut(0), stage(0), character(0), stageBank(0), stageIndex(0), stageMap(0),
      track(-1), stream(0), musicState(MusicIdle), loadState(2), loop(false), fading(false),
      musicLevel(0), fadeAmount(0), fadeStep(0), mapFiles(0)
{
    mediaRoot = "d:\\Media\\";
    mediaRoot = "d:\\Media\\";
    musicFiles = new MediaArchive;
    musicFiles->open((mediaRoot + "s.con").c_str());
    voiceFiles = new MediaArchive;
    voiceFiles->open((mediaRoot + "e.con").c_str());
    clearBankCache();
    while (!musicFiles->extractFile("ten3fx.bin", "z:\\ten3fx.bin", 0)) {
    }

    mixer = new AudioMixer("z:\\ten3fx.bin");
    mixer->createScene(&scene);
    for (int channel = 0; channel < EffectChannels; ++channel) {
        effects[channel].sound = 0;
        effects[channel].id = 0xffff;
    }
    nextSlot = 0;
    mixer->createBank(&commonBank);
    mixer->createBank(&stageBank);
    mixer->createBank(&sceneBank);
    for (int bankIndex = 0; bankIndex < 2; ++bankIndex)
        mixer->createBank(&playerBanks[bankIndex]);

    memset(&environment, 0, sizeof(environment));
    setDistanceFactor(mixer->device(), soundDistanceFactor, 1);
    mixer->markChanged();
}

void initAudio()
{
    if (!gameAudio)
        gameAudio = new GameAudio;
    unsigned short music = volumeSetting(gameSave.data.musicVolume);
    unsigned short effects = volumeSetting(gameSave.data.effectsVolume);
    setMusicVolume(music, music);
    setEffectsVolume(effects, effects);
    gameAudio->loadCommonBank();
    gameAudio->startAt(79, 0, 0, 0, true, false);
}

void updateAudio()
{
    gameAudio->update();
}
