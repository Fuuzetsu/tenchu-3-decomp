#include "fade.h"
#include "linkage.h"
#include "mission.h"
#include "save_task.h"
#include "settings.h"
#include "stage_resources.h"

DATA_SECTION int titleReturn = 0;
void resetProcessEffects();

void createMission(short idleSeconds, short limitSeconds)
{
    Task *task = createTask(beginStartup, -32766, sizeof(Mission), "Procs");
    Mission *state = (Mission *)task;
    task->group = 1;
    state->substep = 0;
    state->scene = 0;
    state->player = 0;
    state->secondPlayer = 0;
    state->unknown44 = 0;
    state->skipIntro = 0;
    state->idleSeconds = idleSeconds;
    state->limitSeconds = limitSeconds;
    state->retries = 0;
    restoreProgress();
    state->resumePhase = 0;
    state->nextMode = 0;
    mission = state;
    missionNumber = 0;
    currentStage = 0;
    displayFlags = 0;
    stageSignals = 0;
}

void resetMissionDisplay()
{
    finishFade(FromBlack);
    screenEffects = 0;
    frameBlend = 48;
    resetProcessEffects();
}

void beginStartup(void *data)
{
    Mission *state = (Mission *)data;
    resetMissionDisplay();
    state->titleCycle = 0;
    state->frames = 0;
    state->substep = 0;
    state->phase = 0;
    stageSignals = 0;
    state->resumePhase = 0;
    titleReturn = 0;
    state->sceneReady = 0;
    startSceneLoad(0, &state->sceneReady);
    state->update = loadStartupSave;
}

void returnToTitle(void *data)
{
    Mission *state = (Mission *)data;
    resetMissionDisplay();
    state->resumePhase = 0;
    state->nextMode = 0;
    state->titleCycle = 0;
    state->frames = 0;
    state->substep = 0;
    state->phase = 0;
    stageSignals = 0;
    titleReturn = 0;
    state->update = updateTitle;
}

void changeMissionProcess(void *data, TaskCallback next)
{
    Mission *state = (Mission *)data;
    resetMissionDisplay();
    state->resumePhase = 0;
    state->frames = 0;
    state->substep = 0;
    state->phase = 0;
    stageSignals = 0;
    state->update = next;
}

void resetMissionProcess(Mission *state)
{
    resetProcessEffects();
    state->resumePhase = 0;
    state->frames = 0;
    state->substep = 0;
    state->phase = 0;
}

void releaseMissionScene(int stage)
{
    int index = stageResourceIndex();
    if (index != -1)
        releaseScene(index);
}

void loadStartupSave(void *data)
{
    Mission *state = (Mission *)data;
    if (!state->sceneReady)
        return;
    switch (state->phase) {
    case 0:
    case 100:
        changeGameMode(14);
        beginAutoLoad();
        state->phase = 200;
    case 200:
        if (activeSaveTask)
            break;
        gameSave.data.musicVolume = newGame.musicVolume;
        gameSave.data.effectsVolume = newGame.effectsVolume;
        swapGameMode();
        applyRegionalEffects();
        state->phase = 1000;
        break;
    case 1000:
        changeMissionProcess(data, playOpening);
        break;
    }
}

void setNextMode(signed char mode)
{
    Mission *state = mission;
    state->nextMode = mode;
}
