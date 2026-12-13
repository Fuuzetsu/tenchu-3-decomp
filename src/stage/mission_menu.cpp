#include "audio.h"
#include "character.h"
#include "environment.h"
#include "fade.h"
#include "linkage.h"
#include "mission.h"
#include "save.h"
#include "session_packet.h"
#include "stage_resources.h"
#include "view.h"

DATA_SECTION int sessionExit = 0;
DATA_SECTION int sessionInterrupted = 0;
DATA_SECTION int returningToLobby = 0;

void prepareMissionMenu();
void openItemSelection(unsigned *choice);
void openCoopSelection(unsigned *choice);
void openCharacterSelection(unsigned *choice, int mode);
void openMissionSelection(unsigned *choice);
void openMissionPreview(unsigned *choice, int stage);

int sessionExitRequested()
{
    return sessionExit;
}

void setSessionExit(int value)
{
    sessionExit = value;
}

int sessionWasInterrupted()
{
    return sessionInterrupted;
}

void setSessionInterruption(int value)
{
    sessionInterrupted = value;
}

void selectMissionItems(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        changeGameMode(ItemScreen);
        retryProgress = progress;
        setupLoadout(0, 1);
        if (currentStage == 26 || currentStage == 17 || currentStage == 16 || currentStage == 28) {
            changeMissionProcess(data, loadMission);
            changeGameMode(2);
            break;
        }
        setStageActive(1);
        setEnvironment(200);
        screenEffects |= FogOverride;
        ++state->phase;
    case 1:
        if (!loadLoopingMusic(6))
            break;
        ++state->phase;
    case 2:
        ++state->phase;
    case 3:
        startFade(20, FromBlack);
        state->menuChoice = 0;
        prepareMissionMenu();
        openItemSelection(&state->menuChoice);
        ++state->phase;
        break;
    case 4:
        switch (state->menuChoice) {
        case 0: return;
        case 1:
            if (fadeMusic(550)) {
                setStageActive(0);
                stageSignals |= 1;
                state->phase = 10;
            }
        }
        break;
    case 10:
        if (musicState() != MusicIdle)
            break;
        changeMissionProcess(data, loadMission);
        changeGameMode(2);
        break;
    }
}

void selectCoopCharacters(void *data)
{
    Mission *process = (Mission *)data;
    unsigned short layout;
    switch (process->phase) {
    case 0:
        gameFlags |= 0x1000000;
        changeGameMode(7);
        if (!loadLoopingMusic(10))
            break;
        process->menuChoice = process->nextMode != 3;
        openCoopSelection(&process->menuChoice);
        ++process->phase;
        break;
    case 1:
        switch (process->menuChoice) {
        case 0: return;
        case 1:
            process->phase = 50;
            gameFlags |= 0x1000000;
            break;
        case 2:
            ++process->phase;
            gameFlags |= 0x1000000;
            break;
        }
        break;
    case 2:
        if (musicState() != MusicIdle)
            break;
        if (sessionWasInterrupted()) {
            setSessionInterruption(0);
            returnToTitle(data);
            process->update = updateSessionMenu;
            process->phase = 11;
            returningToLobby = 1;
            break;
        }
        returnToTitle(data);
        break;
    case 50:
        setupLoadout(0, 1);
        giveStartingItems(0);
        setupLoadout(1, 1);
        giveStartingItems(1);
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        screenEffects |= FogOverride;
        layout = stageLayout;
        loadPlayerSounds(layout, 1);
        ++process->phase;
        break;
    case 51:
        if (!playerSoundsReady())
            break;
        layout = secondLayout;
        loadPlayerSounds(layout, 2);
        ++process->phase;
    case 52:
        if (!playerSoundsReady())
            break;
        if (onlineSessionActive()) {
            queueSessionSignal(1);
            ignoreSessionTimeout = 1;
        }
        resetMissionProcess(process);
        changeGameMode(2);
        process->update = loadMission;
        break;
    }
}

void selectCharacters(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        changeGameMode(7);
        if (!loadLoopingMusic(10))
            break;
        ++state->phase;
    case 1:
        gameFlags |= 0x1000000;
        state->sceneReady = 0;
        startSceneLoad(18, &state->sceneReady);
        cameras[2].farMargin = 1;
        cameras[2].nearMargin = 1;
        ++state->phase;
    case 2:
        if (state->sceneReady)
            ++state->phase;
        break;
    case 3:
        gameFlags &= ~0x1800000;
        setEnvironment(200);
        startFade(20, FromBlack);
        state->menuChoice = 0;
        prepareMissionMenu();
        openCharacterSelection(&state->menuChoice, 0);
        ++state->phase;
        break;
    case 4:
        switch (state->menuChoice) {
        case 0: return;
        case 1:
        case 2:
            state->menuChoice += 20;
            state->phase = 10;
            gameFlags |= 0x1000000;
            break;
        }
        break;
    case 10:
        releaseScene(18);
        state->phase = state->menuChoice;
        break;
    case 21:
        if (musicState() != MusicIdle)
            break;
        returnToTitle(state);
        break;
    case 22:
        loadPlayerSounds(stageLayout, 1);
        ++state->phase;
    case 23:
        if (!playerSoundsReady())
            break;
        if (gameFlags & SplitScreen) {
            loadPlayerSounds(secondLayout, 2);
            ++state->phase;
        } else {
            state->phase = 30;
        }
        break;
    case 24:
        if (!playerSoundsReady())
            break;
        state->phase = 30;
    case 30:
        resetMissionProcess(state);
        state->update = selectMission;
        if (!stageLayout && !(progress.flags[1] & 2))
            currentStage = 26;
        break;
    }
}

void selectMission(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        changeGameMode(MissionScreen);
        if (currentStage == 26) {
            state->phase = 50;
            break;
        }
        openMissionSelection(&state->menuChoice);
        ++state->phase;
        break;
    case 1:
        switch (state->menuChoice) {
        case 1:
            ++state->phase;
            gameFlags |= 0x1000000;
            break;
        case 2:
            resetMissionProcess(state);
            state->update = selectCharacters;
            break;
        }
        break;
    case 2:
        ++state->phase;
        break;
    case 3:
        ++state->phase;
        break;
    case 4:
        state->phase = 50;
        missionNumber = missionSlot(stageLayout, currentStage);
        break;
    case 50:
        resetMissionProcess(state);
        state->update = showMissionPreview;
        break;
    }
}

void showMissionPreview(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        if (currentStage > 8 && currentStage != 17 && currentStage < 29) {
            state->phase = 3;
        } else {
            changeGameMode(10);
            screenEffects &= ~BlendModeMask;
            screenEffects |= FogOverride;
            primaryCamera->farMargin = 0;
            state->sceneReady = 0;
            startSceneLoad(19, &state->sceneReady);
            ++state->phase;
        }
        break;
    case 1:
        if (!state->sceneReady)
            break;
        state->menuChoice = 0;
        openMissionPreview(&state->menuChoice, currentStage);
        ++state->phase;
    case 2:
        if (!state->menuChoice)
            break;
        ++state->phase;
    case 3:
        releaseScene(19);
        resetMissionProcess(state);
        state->update = selectMissionItems;
        break;
    }
}
