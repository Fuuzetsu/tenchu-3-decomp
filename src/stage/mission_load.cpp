#include "area_loading.h"
#include "audio.h"
#include "body_list.h"
#include "enemy.h"
#include "environment.h"
#include "fade.h"
#include "item_manager.h"
#include "linkage.h"
#include "mission.h"
#include "session_packet.h"
#include "stage_collision.h"
#include "stage_control.h"
#include "stage_props.h"
#include "stage_resources.h"
#include "weapon_effects.h"

extern int cableConnected;

// Stage by player layout. Extra character layouts reuse column zero.
DATA_SECTION unsigned char preloadStageSounds[31][3] = {
    {0,1,1}, {0,1,1}, {0,1,1}, {0,1,1}, {1,1,0},
    {0,1,1}, {1,1,1}, {1,0,1}, {1,1,1}, {1,1,1},
    {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1},
    {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1},
    {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1},
    {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1}, {1,1,1},
    {1,1,1}
};

void loadMission(void *data)
{
    Mission *process = (Mission *)data;
    int layout;
    stageValue674 = 0;
    switch (process->phase) {
    case 0:
        commonResourcesReady = 0;
        gameFlags |= 0x1000000;
        layout = stageLayout;
        if (layout > 2)
            layout = 0;
        if (!preloadStageSounds[currentStage][layout]) {
            process->phase = 10;
            break;
        }
        loadStageSounds(currentStage);
        ++process->phase;
    case 1:
        if (!stageSoundsReady())
            break;
        process->phase = 10;
        break;
    case 10:
        process->sceneReady = 0;
        startFade(5, ToBlack);
        startSceneLoad(1, &process->sceneReady);
        resetLights();
        startBodyContacts();
        beginCollisionLoad(currentStage);
        resetNoticeableItems();
        resetFallenActors();
        process->loadProgress = 0;
        screenEffects &= ~BlendModeMask;
        frameBlend = 0;
        ++process->phase;
        break;
    case 11:
        if (!commonResourcesReady)
            break;
        gameFlags &= ~0x1800000;
        process->loadingScreen = 0;
        openLoadingScreen(&process->loadingScreen, currentStage);
        startFade(60, FromBlack);
        ++process->phase;
    case 12:
        if (!process->sceneReady)
            break;
        resetStage();
        process->sceneReady = 0;
        startSceneLoad(stageResourceIndex(), &process->sceneReady);
        ++process->phase;
        break;
    case 13:
        if (!process->sceneReady)
            break;
        ++process->phase;
        break;
    case 14:
        if (!loadStage())
            break;
        process->loadProgress = 1;
        ++process->phase;
        break;
    case 15:
        if (!loadCollision())
            break;
        createStageProps();
        ++process->phase;
        break;
    case 16:
        process->loadingScreen = 1;
        controlLocks = 0;
        process->player = createPlayer(0, stageLayout);
        playerActors[0] = process->player;
        if (gameFlags & SplitScreen) {
            process->secondPlayer = createPlayer(1, secondLayout);
            playerActors[1] = process->secondPlayer;
        }
        ++process->phase;
        break;
    case 17:
        if (process->loadingScreen != -1)
            break;
        initWeaponEffects();
        loadStageLighting(currentStage);
        stageLoadStep = 0;
        ++process->phase;
        break;
    case 18:
        if (startStageScene(currentStage)) {
            if (onlineEnabled && cableConnected) {
                queueSessionSignal(2);
                ++process->phase;
            } else {
                resetMissionProcess(process);
                process->update = runMission;
            }
        }
        break;
    case 19:
        if ((sessionSignals() & 2) || sessionInterrupted) {
            clearSessionSignal(1);
            clearSessionSignal(2);
            peerReady = 0;
            resetSessionFrames();
            resetMissionProcess(process);
            process->update = runMission;
        }
        break;
    case 20:
        if (musicState() != MusicIdle)
            break;
        returnToTitle(data);
        break;
    }
}
