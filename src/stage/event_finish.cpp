#include "area_loading.h"
#include "audio.h"
#include "clear_event.h"
#include "fade.h"
#include "mission_event.h"
#include "model.h"
#include "screen.h"
#include "stage.h"
#include "stage_props.h"

// The stage exit path drains the channels and music without bringing
// back the level's sound bank or controls.
void exitEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    int channel;
    eventState = 64;
    switch (manager->phase) {
    case 0:
        gameFlags |= 0x1000000;
        for (channel = 0; channel < 24; ++channel)
            stopChannel((unsigned char)(channel + 1));
        ++manager->phase;
    case 1:
        if (eventMusicAction) {
            updateEventMusic();
            break;
        }
        ++manager->phase;
    case 2:
        gameFlags &= ~0x1800000;
        playerActors[0]->requests |= 2;
        missionFlags = 0;
        ++manager->phase;
    case 3:
        releaseEvent((Task *)task);
    }
}

void finishEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    signed char *banks;
    int slot;
    eventState = 16;
    drawEventBlackout(manager);
    switch (manager->phase) {
    case 0:
        startFade(1, ToBlack);
        ++manager->phase;
    case 1:
        gameFlags |= 0x1800000;
        for (slot = 0; slot < 24; ++slot)
            stopChannel((unsigned char)(slot + 1));
        ++manager->phase;
    case 2:
        if (eventMusicAction)
            break;
        ++manager->phase;
        break;
    case 3:
        if (areaLoadActive == 1)
            break;
        if (sceneFlags == 1) {
            manager->phase = 5;
            break;
        }
        if (eventFlags & 2) {
            manager->phase = 100;
        } else {
            if (currentStage >= 10) {
                if (currentStage == 16)
                    banks = afterEventBanks[10][stageLayout];
                else if (currentStage == 17)
                    banks = afterEventBanks[11][stageLayout];
                else if (currentStage == 26)
                    banks = afterEventBanks[12][stageLayout];
                else if (currentStage == 29)
                    banks = afterEventBanks[13][stageLayout];
                else if (currentStage == 30)
                    banks = afterEventBanks[14][stageLayout];
                else
                    banks = 0;
            } else {
                banks = afterEventBanks[currentStage][stageLayout];
            }
            if (banks) {
                if (stageEventIndex) {
                    if (banks[stageEventIndex - 1] == -1)
                        loadStageVariant(currentStage, stageLayout, 0);
                    else
                        loadStageVariant(currentStage, stageLayout, banks[stageEventIndex - 1]);
                } else {
                    loadStageVariant(currentStage, stageLayout, 0);
                }
            }
            ++manager->phase;
        }
        break;
    case 4:
        if (!stageSoundsReady())
            break;
        ++manager->phase;
        gameFlags &= ~0x1800000;
    default:
        if (!stageLayout && currentStage == 4 && stageEventIndex == 2) {
            swapModelResources(2, 3);
            restoreHealth(0);
            clearActorStatusBit0(playerActors[0]);
        }
        manager->phase = 0;
        if (!(eventFlags & 2)) {
            startFade(gameFlags & Timing50Hz ? 37 : 45, FromBlack);
            startStageAmbience();
            enableClearEvent();
            timerFlags &= ~1;
            controlLocks &= ~9;
            closeSceneSounds();
            if (previousEventMode == 2)
                changeGameMode(InMission);
            else
                changeGameMode(previousEventMode);
        } else {
            gameFlags |= 0x1800000;
        }
        missionFlags &= 2;
        eventRequests = 0;
        if (stageEventIndex >= stageEventCount)
            manager->update = idleEvent;
        else
            manager->update = loadEvent;
    }
    updateEventMusic();
}

void idleEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    eventState = 32;
    if (releaseEvent((Task *)task))
        return;
    updateEventMusic();
}
