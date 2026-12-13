#include "audio.h"
#include "character.h"
#include "enemy_data.h"
#include "linkage.h"
#include "mission.h"
#include "movie.h"
#include "save.h"
#include "settings.h"
#include "stage_resources.h"
#include "view.h"

extern "C" void *memcpy(void *out, const void *src, unsigned bytes);
void setLocalPlayers(int count);

DATA_SECTION Loadout backupLoadouts[2] = {};

TitleTask *startTitleMenu(int seconds, unsigned *choice)
{
    TaskCallback callback = releaseLanguage == Japanese ? updateJapaneseTitle : updateLocalizedTitle;
    TitleTask *title = (TitleTask *)createTask(callback, 30000, sizeof(TitleTask), "Title");
    title->phase = 0;
    title->timeout = seconds * 60;
    title->choice = choice;
    clearActiveSkills();
    gameFlags &= ~SplitScreen;
    return title;
}

void updateTitle(void *data)
{
    Mission *process = (Mission *)data;
    int layout;
    switch (process->phase) {
    case 0:
        changeGameMode(TitleScreen);
        resetLights();
        screenEffects &= ~BlendModeMask;
        primaryCamera->farMargin = 0;
        if (!process->skipIntro) {
            playerPort[0] = playerPort[1] = UnassignedPort;
            process->frames = 0;
            ++process->phase;
        } else {
            process->skipIntro = 0;
            process->phase = 10;
        }
        break;
    case 1:
        if (process->frames > 15)
            ++process->phase;
        ++process->frames;
        break;
    case 2:
        if (musicState() != MusicIdle)
            break;
        ++process->phase;
    case 3:
        gameFlags |= 0x1000000;
        storyMovie = 2;
        storyMoviePlaying = 0;
        movieStopRequested = 0;
        process->frames = 0;
        ++process->titleCycle;
        ++process->phase;
        break;
    case 4:
        if (!storyMovie) {
            gameFlags |= 0x1000000;
            if (process->frames > 2)
                ++process->phase;
            ++process->frames;
        }
        break;
    case 5:
        ++process->phase;
        break;
    case 6:
        process->phase = 10;
        break;
    case 10:
        if (!titleReturn) {
            if (loadMusic(2))
                ++process->phase;
        } else {
            ++process->phase;
        }
        break;
    case 11:
        gameFlags &= ~0x1800000;
        resetInventory(0);
        resetInventory(1);
        process->menuChoice = 0;
        if (process->titleCycle < 5)
            startTitleMenu(30, &process->menuChoice);
        else
            startTitleMenu(30, &process->menuChoice);
        ++process->phase;
    case 12:
        if (!titleReturn) {
            if (playMusic(2))
                ++process->phase;
        } else {
            ++process->phase;
        }
        break;
    case 13:
        switch (process->menuChoice) {
        case 0: return;
        case 1: ++process->phase; break;
        case 2: process->phase = 100; break;
        case 3: process->phase = 200; break;
        case 4: process->phase = 300; break;
        case 5: process->phase = 400; break;
        case 10: process->phase = 500; break;
        case 100:
            process->menuChoice = 1;
            process->phase = 1000;
            return;
        case 101:
            process->menuChoice = 1;
            process->phase = 1000;
            return;
        case 102:
            process->menuChoice = 1;
            process->phase = 1000;
            return;
        case 103:
            process->menuChoice = 1;
            process->phase = 1000;
            return;
        case (unsigned)-2:
            process->phase = 0;
            return;
        case (unsigned)-1:
            changeMissionProcess(data, playOpening);
            return;
        }
        break;
    case 14:
        resetMissionDisplay();
        changeGameMode(7);
        resetMissionProcess(process);
        if (gameFlags & SplitScreen) {
            setLocalPlayers(2);
            process->update = selectMultiplayerCharacters;
        } else {
            process->update = selectCharacters;
        }
        break;
    case 100:
        resetMissionDisplay();
        stageLayout = 0;
        enemyLayout = 0;
        loadPlayerSounds(stageLayout, 1);
        ++process->phase;
        gameFlags |= 0x1000000;
    case 101:
        if (!playerSoundsReady())
            break;
        missionNumber = missionSlot(stageLayout, currentStage);
        resetMissionProcess(process);
        process->update = showMissionPreview;
        changeGameMode(10);
        break;
    case 200:
        resetMissionDisplay();
        stageLayout = 0;
        enemyLayout = 0;
        loadPlayerSounds(stageLayout, 1);
        ++process->phase;
    case 201:
        if (!playerSoundsReady())
            break;
        missionNumber = missionSlot(stageLayout, currentStage);
        resetMissionProcess(process);
        process->update = selectMissionItems;
        changeGameMode(ItemScreen);
        break;
    case 300:
        resetMissionDisplay();
        stageLayout = 0;
        enemyLayout = 0;
        loadPlayerSounds(stageLayout, 1);
        ++process->phase;
    case 301:
        if (!playerSoundsReady())
            break;
        missionNumber = missionSlot(stageLayout, currentStage);
        resetMissionProcess(process);
        process->update = selectMissionItems;
        changeGameMode(ItemScreen);
        break;
    case 400:
        gameFlags |= 0x1000000;
        resetMissionDisplay();
        resetMissionProcess(process);
        process->update = updateSessionMenu;
        break;
    case 500:
        setupLoadout(0, 1);
        memcpy(backupLoadouts, loadouts, sizeof(Loadout));
        layout = stageLayout;
        loadPlayerSounds(layout, 1);
        ++process->phase;
    case 501:
        if (!playerSoundsReady())
            break;
        if (gameFlags & SplitScreen) {
            setLocalPlayers(2);
            loadPlayerSounds(secondLayout, 2);
            setupLoadout(1, 1);
            ++process->phase;
        } else {
            process->phase += 2;
        }
        break;
    case 502:
        if (!playerSoundsReady())
            break;
        ++process->phase;
    case 503:
        if (currentStage <= 9 || currentStage == 17 || currentStage == 29 || currentStage == 30)
            missionNumber = missionSlot(stageLayout, currentStage);
        retryProgress = progress;
        resetMissionProcess(process);
        changeGameMode(2);
        process->update = loadMission;
        break;
    case 1000:
        if (!process->menuChoice)
            break;
        ++process->phase;
    case 1001:
        process->phase = 10;
        break;
    }
}
