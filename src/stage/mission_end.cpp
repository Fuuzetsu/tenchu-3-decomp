#include "credits.h"
#include "audio.h"
#include "character.h"
#include "environment.h"
#include "linkage.h"
#include "mission.h"
#include "movie.h"
#include "save_task.h"
#include "stage_resources.h"
#include "view.h"

DATA_SECTION signed char creditsComplete = 0;
int checkEffectVolumes(unsigned short left, unsigned short right, unsigned short other);

void finishMission(void *data)
{
    Mission *state = (Mission *)data;
    switch (currentStage) {
    case 0:
        if (stageLayout == Tesshu) {
            releaseScene(1);
            resetMissionProcess(state);
            state->update = showCredits;
            break;
        }
        goto results;
    case 9:
        if (stageLayout == Ayame) {
            releaseScene(1);
            resetMissionProcess(state);
            state->update = showCredits;
            break;
        }
        goto results;
    case 17:
        releaseScene(1);
        resetMissionProcess(state);
        state->update = playEnding;
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16:
    case 18: case 20: case 21: case 22: case 23: case 24: case 25:
    case 26: case 28: case 29: case 30:
results:
        releaseScene(1);
        resetMissionProcess(state);
        if (gameFlags & SplitScreen)
            state->update = showCoopResults;
        else
            state->update = showResults;
        break;
    }
}

void playEnding(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        if (musicState() != MusicIdle)
            break;
        resetEffects();
        state->frames = 0;
        ++state->phase;
        break;
    case 1:
        if (state->frames > 2)
            ++state->phase;
        ++state->frames;
        break;
    case 2:
        gameFlags |= 0x1000000;
        storyMovie = 3;
        storyMoviePlaying = 0;
        movieStopRequested = 0;
        ++state->phase;
        break;
    case 3:
        if (!storyMovie)
            ++state->phase;
        break;
    case 4:
        resetMissionProcess(state);
        state->update = showResults;
        break;
    }
}

void showCredits(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        changeGameMode(10);
        screenEffects &= ~BlendModeMask;
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        screenEffects |= FogOverride;
        primaryCamera->farMargin = 0;
        state->menuChoice = 0;
        ++state->phase;
        break;
    case 1:
        startCredits(&state->menuChoice, 0);
        ++state->phase;
    case 2:
        if (!state->menuChoice)
            break;
        ++state->phase;
    case 3:
        creditsComplete = 1;
        ++state->phase;
        break;
    case 4:
        if (creditsComplete) {
            changeGameMode(11);
            resetMissionProcess(state);
            state->update = showResults;
        }
        break;
    }
}

void exitMission(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        checkEffectVolumes(0, 0, 0);
        ++state->phase;
        break;
    case 1:
        if (musicState() == MusicIdle) {
            releaseMissionScene(currentStage);
            releaseScene(1);
            returnToTitle(data);
        }
        break;
    }
}

int saveAfterMission(Mission *state)
{
    state->retries = 0;
    if (currentStage == 28)
        return 0;
    if (getGameMode() == 12 || getGameMode() == 13)
        return 0;
    if (gameSave.data.settings[1]) {
        changeGameMode(14);
        beginSave(1);
        return 1;
    }
    return 0;
}

int missionSaveFinished(Mission *state)
{
    if (activeSaveTask)
        return 0;
    swapGameMode();
    return 1;
}
