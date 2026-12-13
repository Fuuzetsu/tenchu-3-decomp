#include "audio.h"
#include "body_list.h"
#include "clear_event.h"
#include "enemy.h"
#include "environment.h"
#include "fade.h"
#include "game_over.h"
#include "mission.h"
#include "save.h"
#include "sky.h"
#include "stage_collision.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "view.h"
#include "weapon_effects.h"

unsigned short gameOverMusic[3] = {5, 30, 29};

#define FAILURE_TITLE() \
    gameFlags |= 0x1000000; \
    returnToTitle(data); \
    if (currentStage == 28) \
        titleReturn = 1

void runGameOver(void *data)
{
    Mission *flow = (Mission *)data;
    switch (flow->phase) {
    case 0:
        if (musicState() == MusicIdle) {
            flow->phase = 2;
            break;
        }
        ++flow->phase;
    case 1:
        if (fadeMusic(850))
            ++flow->phase;
        break;
    case 2:
        cameras[2].farMargin = 1;
        cameras[2].nearMargin = 1;
        flow->frames = 90;
        ++flow->phase;
        break;
    case 3:
        if (flow->frames-- > 0)
            break;
        flow->frames = 90;
        startFade(flow->frames, ToBlack);
        flow->phase = 20;
        break;
    case 20:
        if (flow->frames-- > 0)
            break;
        gameFlags |= 0x1000000;
        screenEffects &= ~BlendModeMask;
        ++flow->phase;
    case 21:
        ++flow->phase;
    case 22:
        stageSignals |= 1;
        removePlayer(flow->player);
        flow->player = 0;
        if (gameFlags & SplitScreen) {
            removePlayer(flow->secondPlayer);
            flow->secondPlayer = 0;
        }
        stopEnemies(0);
        stopWeaponEffects();
        setClearEventFinished(1);
        stopSky();
        releaseCameraControllers();
        ++flow->phase;
    case 23:
        if (releaseStage())
            ++flow->phase;
        break;
    case 24:
        stopFootprints();
        stopBodyContacts();
        releaseCollision();
        releaseMissionScene(currentStage);
        releaseScene(1);
        cameras[2].farMargin = 0;
        cameras[2].nearMargin = 0;
        flow->frames = 0;
        flow->phase = 30;
        break;

    case 30:
        changeGameMode(6);
        if (loadMusic(gameOverMusic[stageLayout]))
            ++flow->phase;
        break;
    case 31:
        flow->sceneReady = 0;
        startSceneLoad(20, &flow->sceneReady);
        prepareMissionMenu();
        gameFlags &= ~SplitScreen;
        ++flow->phase;
        break;
    case 32:
        if (!flow->sceneReady)
            break;
        flow->menuChoice = 0;
        startGameOver((int *)&flow->menuChoice);
        ++flow->phase;
        break;
    case 33:
        ++flow->phase;
    case 34:
        switch (flow->menuChoice) {
        case 0:
            return;
        case 1:
            flow->resumePhase = 100;
            ++flow->phase;
            break;
        case 2:
            flow->resumePhase = 200;
            ++flow->phase;
            break;
        }
        break;
    case 35:
        releaseScene(20);
        if (!(gameFlags & SplitScreen) && gameSave.data.difficulty <= 1)
            restoreRetryInventory();
        switch (musicState()) {
        case MusicIdle:
        case MusicFading:
            flow->phase = 37;
            break;
        case MusicLoading:
        case MusicPlaying:
        case MusicStopped:
            ++flow->phase;
            break;
        }
        break;
    case 36:
        if (closeMusic())
            ++flow->phase;
        break;
    case 37:
        if (musicState() != MusicIdle)
            break;
        flow->phase = flow->resumePhase;
        break;

    case 100:
        if (flow->retries ? 1 : 0) {
            if (!saveAfterMission(flow)) {
                FAILURE_TITLE();
                break;
            }
        } else {
            FAILURE_TITLE();
            break;
        }
        screenEffects &= ~BlendModeMask;
        finishFade(FromBlack);
        screenEffects |= FogOverride;
        prepareMissionMenu();
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        screenEffects |= FogOverride;
        ++flow->phase;
        break;
    case 101:
        if (!missionSaveFinished(flow))
            break;
        FAILURE_TITLE();
        break;
    case 200:
        changeMissionProcess(data, selectMissionItems);
        changeGameMode(ItemScreen);
        break;
    }
}
