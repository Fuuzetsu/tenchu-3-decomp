#include "area_loading.h"
#include "audio.h"
#include "controller.h"
#include "fade.h"
#include "linkage.h"
#include "mission_event.h"
#include "stage.h"
#include "stage_props.h"

DATA_SECTION unsigned healthDisplayCount = 0;
DATA_SECTION unsigned secondHealthDisplayCount = 0;
DATA_SECTION short sceneLightCount = 0;
DATA_SECTION short stageLightCount = 0;
DATA_SECTION short indexedLightCount = 0;
DATA_SECTION unsigned char eventChannels[24] = {};
DATA_SECTION int ambienceDepth = 0;

void startStageAmbience()
{
    switch (currentStage) {
    case 0: case 16:
        loopChannelEffect(3064, 23, MaxVolume, MaxVolume);
        break;
    case 26:
        loopChannelEffect(3470, 23, MaxVolume, MaxVolume);
    }
    ++ambienceDepth;
}

void stopStageAmbience()
{
    switch (currentStage) {
    case 0: case 16:
        stopEffect(3064);
        break;
    case 26:
        stopEffect(3470);
    }
    --ambienceDepth;
}

void beginEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    eventState = 2;
    switch (manager->phase) {
    case 0:
        gameFlags |= 0x1800000;
        ++manager->phase;
    case 1:
        if (!waitForAreaLoads())
            break;
        manager->phase = 0;
        manager->update = prepareEvent;
    }
}

#define LOAD_PLAYER_SOUNDS(player) \
    if (currentStage == 8 || currentStage == 9) { \
        if (eventRoute[player] == 1) \
            loadSceneSounds(branchSceneSounds[currentStage - 8][player][stageEventIndex], currentStage, player); \
        else \
            loadSceneSounds(branchSceneSounds[currentStage - 6][player][stageEventIndex], currentStage, player); \
    } else { \
        loadSceneSounds(stageSceneSounds[currentStage][player][stageEventIndex], currentStage, player); \
    }

void prepareEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    int channel;
    eventState = 4;
    switch (manager->phase) {
    case 0:
        healthDisplayCount = secondHealthDisplayCount = 0;
        stopStageAmbience();
        missionFlags |= SceneRunning | SceneStarting;
        eventRequests |= 2;
        startFade(1, ToBlack);
        clearAreaLights();
        sceneLightCount = 0;
        stageLightCount = 0;
        indexedLightCount = 0;
        for (channel = 0; channel < 24; ++channel)
            eventChannels[channel] = 0;
        if (sceneFlags == 1) {
            manager->phase = 2;
            break;
        }
        if (eventFlags & 2) {
            if (eventFlags & 4) {
                eventFlags &= ~6;
                manager->phase = 2;
                break;
            }
            eventFlags &= ~6;
        }
        if (stageLayout == 0) {
            LOAD_PLAYER_SOUNDS(0)
        } else if (stageLayout == 1) {
            LOAD_PLAYER_SOUNDS(1)
        } else {
            loadSceneSounds(stageSceneSounds[currentStage][2][stageEventIndex], currentStage, 2);
        }
        eventCut = 0;
        ++manager->phase;
    case 1:
        if (!sceneSoundsReady())
            break;
        ++manager->phase;
    default:
        gameFlags &= ~0x1800000;
        manager->phase = 0;
        controllerFlags = 0;
        manager->update = playEvent;
        manager->alternate = idleTask;
    }
    updateEventMusic();
}
