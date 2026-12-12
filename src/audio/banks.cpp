#include "audio.h"
#include "audio_api.h"
#include "block_pool.h"
#include "results.h"
#include "settings.h"

void GameAudio::closeStageBank()
{
    stopBank(stageBank);
    stageBank->close();
    if (stageMap) {
        resourcePool.release((void **)&stageMap);
        stageMap = 0;
    }
}

void GameAudio::closeSceneBank()
{
    stopBank(sceneBank);
    sceneBank->close();
}

void GameAudio::closePlayerBanks()
{
    for (int i = 0; i < 2; ++i) {
        stopBank(playerBanks[i]);
        playerBanks[i]->close();
    }
}

void GameAudio::loadCommonBank()
{
    stopBank(commonBank);
    commonBank->open("z:\\Common\\", "English\\", voiceFiles, "Common.mlp", "Common.mls");
    while (!commonBank->ready()) {
    }
}

bool GameAudio::stageBankReady()
{
    bool ready = false;
    if (stageBank->ready() == true) {
        if (!stageMap && mapFiles)
            stageMap = (unsigned short *)mapFiles->readEntry(path.c_str(), 0);
        ready = stageMap != 0;
    }
    return ready;
}

bool GameAudio::sceneBankReady()
{
    bool ready = sceneBank->ready();
    return ready;
}

bool GameAudio::playerBankReady()
{
    bool ready = playerBanks[player]->ready();
    return ready;
}

int GameAudio::sampleIndex(int id)
{
    return id % 1000 - 1;
}

SoundBank *GameAudio::selectBank(unsigned short id, unsigned short *mapped)
{
    int group = id / 1000;
    SoundBank *bank = 0;
    switch (group) {
    case 0:
        bank = commonBank;
        *mapped = id;
        break;
    case 1:
        bank = playerBanks[0];
        *mapped = id;
        break;
    case 2:
        bank = playerBanks[1];
        *mapped = id;
        break;
    case 3:
        if (stageMap) {
            bank = stageBank;
            *mapped = stageMap[sampleIndex(id)];
        }
        break;
    case 4:
        bank = sceneBank;
        *mapped = id;
        break;
    default:
        *mapped = id;
    }
    return bank;
}

void loadSceneSounds(int cut, int stage, int character)
{
    gameAudio->loadSceneBank(cut, stage, character, voiceLanguage);
}

int sceneSoundsReady()
{
    return gameAudio->sceneBankReady();
}

void loadStageSounds(int stage)
{
    int character = missionStats[0].character;
    if (character > 2)
        character = 0;
    loadCharacterSounds(stage, character);
}

void loadCharacterSounds(int stage, int character)
{
    loadStageVariant(stage, character, 0);
}

void loadStageVariant(int stage, int character, int variant)
{
    gameAudio->loadStageBank(stage, character, variant, voiceLanguage);
}

int stageSoundsReady()
{
    if (gameAudio->stageBankReady())
        return 1;
    return 0;
}

void loadPlayerSounds(int character, int player)
{
    gameAudio->loadPlayerBank(character, player - 1, voiceLanguage);
}

int playerSoundsReady()
{
    if (gameAudio->playerBankReady())
        return 1;
    return 0;
}

void closeSceneSounds()
{
    gameAudio->closeSceneBank();
}
