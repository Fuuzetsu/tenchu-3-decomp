#include "inventory.h"
#include "ambient_sound.h"
#include "audio.h"
#include "blood_effects.h"
#include "body_list.h"
#include "clear_event.h"
#include "continue.h"
#include "controller.h"
#include "cut_actions.h"
#include "cut_circle.h"
#include "enemy.h"
#include "environment.h"
#include "fade.h"
#include "fire_breath.h"
#include "flying_effects.h"
#include "foliage.h"
#include "item_manager.h"
#include "joint_flames.h"
#include "lava.h"
#include "linkage.h"
#include "mission.h"
#include "puppet.h"
#include "results.h"
#include "save.h"
#include "screen_capture.h"
#include "sky.h"
#include "stage_collision.h"
#include "stage_control.h"
#include "stage_items.h"
#include "stage_layers.h"
#include "stage_resources.h"
#include "stage_transition.h"
#include "stealth_gauge.h"
#include "view.h"
#include "weapon_effects.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);

DATA_SECTION VersusRecord versusRecord = {};
DATA_SECTION int missionModelCounter = 0;

void startStageLights();
void startStage4Waterfalls();
void startStage6Waterfalls();
void startSeals();
void startStage30Effects();
void startStageAnimations(int stage);
Task *startWindowLights();
void startMiniMaps();
int checkEffectVolumes(unsigned short left, unsigned short right, unsigned short other);

enum MissionSignal {
    ReturnRequested = 2, StageComplete = 4, StageFailed = 8,
    RestoringPlayer = 16, DeclinedContinue = 32,
    RestartRequested = 64, ChangeItemsRequested = 128
};

enum PlayerRequest {
    PlayerFailed = 1, PlayerFinished = 2, ResolveDefeat = 64,
    RestartStage = 256, ChangeItems = 512
};

// Both exit paths wait for music to stop, then release the scene over
// several frames. Session exit falls straight through to closeMusic.
#define CHECK_EXIT_MUSIC(ready, wait) \
    switch (musicState()) { \
    case MusicPlaying: \
    case MusicStopped: \
        ++flow->phase; \
        break; \
    case MusicIdle: \
        flow->phase = ready; \
        break; \
    case MusicFading: \
        flow->phase = wait; \
        break; \
    }

#define RELEASE_PLAYERS() \
    stageSignals |= EndStage; \
    removePlayer(flow->player); \
    flow->player = 0; \
    if (gameFlags & SplitScreen) { \
        removePlayer(flow->secondPlayer); \
        flow->secondPlayer = 0; \
        gameAudio->setDistanceOnly(false); \
        gameAudio->setListener(0); \
    } \
    stopEnemies(0); \
    stopWeaponEffects(); \
    setClearEventFinished(1); \
    releaseCameraControllers(); \
    stopSky(); \
    ++flow->phase

#define RELEASE_STAGE() \
    if (!releaseStage()) \
        break; \
    cameras[2].farMargin = -1; \
    cameras[2].nearMargin = -1; \
    setFog(7000, 10000, 0, 0, 0, 0, 1); \
    ++flow->phase

void runMission(void *data)
{
    Mission *flow = (Mission *)data;
    switch (flow->phase) {
    case 0:
        changeGameMode(2);
        if (!activateActor(flow->player))
            break;
        if (gameFlags & SplitScreen) {
            activateActor(flow->secondPlayer);
            ++versusRecord.starts;
            if (!onlineSessionActive()) {
                gameAudio->setDistanceOnly(true);
                gameAudio->setListener(2);
            } else if (isSessionConnected()) {
                if (isSessionHost()) {
                    gameAudio->setDistanceOnly(false);
                    gameAudio->setListener(0);
                } else {
                    gameAudio->setDistanceOnly(false);
                    gameAudio->setListener(1);
                }
            } else {
                gameAudio->setDistanceOnly(true);
                gameAudio->setListener(2);
            }
        }
        startStageIntro(0);
        setCaptureSize(960, 360);
        missionModelCounter = 0;
        switch (currentStage) {
        case 17:
            giveStartingItems(0);
            break;
        case 0:
        case 16:
        case 28:
            startStageLights();
            break;
        case 4:
            startStage4Waterfalls();
            break;
        case 5:
        case 11:
            startFireBreathManager();
            startSeals();
            break;
        case 6:
            startStage6Waterfalls();
            break;
        case 7:
            startLavaEffects();
            startGroundCircle();
            break;
        case 8:
            startFireBreathManager();
            break;
        case 9:
            startCutSphere();
            startFireBreathManager();
            break;
        case 12:
            createFireflies();
            break;
        case 26:
            createMosquitoes();
            break;
        case 30:
            startStage30Effects();
            break;
        }
        if (currentStage != 26 && currentStage != 16 &&
            (flow->nextMode == 1 || flow->nextMode == 3))
            ++flow->retries;
        setStageActive(1);
        setEnvironment(currentStage);
        startAmbientSounds();
        startItemManager();
        initEnemies(currentStage);
        startStageAnimations(currentStage);
        createBloodMarks();
        createBurningManager();
        initPuppets();
        startStageItems();
        createStealthGauge(0);
        startWindowLights();
        startStageWind(currentStage);
        startMiniMaps();
        startFootprints();
        resetStageLayers();
        ++flow->phase;
    case 1:
        ++flow->phase;
    case 2:
        if (startStageIntro(1))
            ++flow->phase;
        break;
    case 3:
        if (!startStageIntro(2))
            break;
        startSky();
        if (currentStage != 29 && currentStage != 30)
            startLandscape();
        flow->frames = 490;
        flow->loadProgress = 0;
        gameFlags &= ~0x1800000;
        indicatorGrayscale = 0;
        ++flow->phase;
        break;
    case 4:
        if (fadeComplete()) {
            changeGameMode(InMission);
            frameTimers[MissionFrames] = 0;
            timerFlags &= ~1;
            startMissionTimer(flow->idleSeconds, flow->limitSeconds);
            flow->resultFlags = 0;
            ++flow->phase;
        } else {
            break;
        }
    case 5:
        if (sessionExitRequested())
            flow->phase = 10000;
        if ((flow->player->requests & PlayerFailed) || (flow->player->requests & PlayerFinished)) {
            changeGameMode(InCutscene);
            if (gameSave.data.difficulty <= 0) {
                if (!(stageSignals & DeclinedContinue) && flow->player->requests == PlayerFailed) {
                    flow->menuChoice = 0;
                    startContinue((int *)&flow->menuChoice);
                    flow->phase = 6;
                    break;
                }
                stageSignals &= ~DeclinedContinue;
            }
            stopMissionTimer();
            stopAmbientSounds();
            if ((flow->player->requests & PlayerFailed) && (flow->player->requests & RestartStage)) {
                stageSignals |= RestartRequested;
                flow->phase = 10;
                break;
            }
            if ((flow->player->requests & PlayerFailed) && (flow->player->requests & ChangeItems)) {
                stageSignals |= ChangeItemsRequested;
                flow->phase = 10;
                break;
            }
            if (currentStage == 28)
                flow->skipIntro = 1;
            if ((flow->player->requests & PlayerFailed) && !(flow->player->requests & ResolveDefeat)) {
                stageSignals |= StageFailed;
                if (currentStage == 16) {
                    flow->phase = 10;
                } else {
                    resetMissionProcess(flow);
                    flow->update = runGameOver;
                }
                break;
            }
            if (flow->player->requests & ResolveDefeat)
                stageSignals |= StageComplete | StageFailed;
            else
                stageSignals |= StageComplete;
            flow->resultFlags = flow->player->requests;
            flow->phase = 10;
        }
        break;
    case 6:
        switch (flow->menuChoice) {
        case 0:
            return;
        case 1:
            stageSignals |= RestoringPlayer;
            flow->player->lighting.renderFlags |= 0x400;
            startFade(30, ToBlack);
            flow->phase = 7;
            break;
        case 2:
            stageSignals |= DeclinedContinue;
            flow->phase = 5;
            break;
        }
        break;
    case 7:
        if (!fadeComplete())
            break;
        flow->player->requests &= ~PlayerFailed;
        restorePlayer(flow->player);
        ++missionStats[0].penaltyCount;
        changeGameMode(InMission);
        startFade(60, FromBlack);
        stageSignals &= ~RestoringPlayer;
        flow->phase = 5;
        break;

    case 10:
        CHECK_EXIT_MUSIC(100, 50);
        break;
    case 11:
        if (closeMusic())
            flow->phase = 100;
        break;
    case 50:
        if (musicState() != MusicIdle)
            break;
        flow->phase = 100;
    case 100:
        stopFootprints();
        RELEASE_PLAYERS();
    case 101:
        RELEASE_STAGE();
        break;
    case 102:
        stopBodyContacts();
        releaseCollision();
        if (stageSignals & RestartRequested) {
            ++flow->phase;
            break;
        }
        if (stageSignals & ChangeItemsRequested) {
            ++flow->phase;
            break;
        }
        if (getGameMode() == 12) {
            stageSignals |= ReturnRequested;
            ++flow->phase;
            break;
        }
        checkEffectVolumes(0, 0, 0);
        flow->phase = 1000;
        break;
    case 103:
        releaseMissionScene(currentStage);
        releaseScene(1);
        ++flow->phase;
        break;
    case 104:
        checkEffectVolumes(0, 0, 0);
        ++flow->phase;
        break;
    case 105:
        if (stageSignals & RestartRequested) {
            flow->phase = 107;
            break;
        }
        if (stageSignals & ChangeItemsRequested) {
            flow->phase = 108;
            break;
        }
        ++flow->phase;
        break;
    case 106:
        flow->retries = 0;
        returnToTitle(data);
        if (!(gameFlags & SplitScreen))
            progress = retryProgress;
        flow->skipIntro = 1;
        stageSignals &= ~ReturnRequested;
        setGameMode(0);
        break;
    case 107:
        flow->retries = 0;
        returnToTitle(data);
        if (!(gameFlags & SplitScreen)) {
            if (currentStage == 17 || currentStage == 28)
                setupLoadout(0, 1);
            else
                memcpy(loadouts, inventoryStorage.backup, sizeof(Loadout));
        }
        changeMissionProcess(data, loadMission);
        changeGameMode(2);
        break;
    case 108:
        flow->retries = 0;
        returnToTitle(data);
        if (!(gameFlags & SplitScreen))
            progress = retryProgress;
        if (currentStage == 28) {
            setGameMode(0);
            titleReturn = 1;
            flow->skipIntro = 1;
        } else {
            changeMissionProcess(data, selectMissionItems);
            changeGameMode(ItemScreen);
        }
        break;
    case 1000:
        screenEffects &= ~BlendModeMask;
        if (currentStage == 16) {
            resetMissionProcess(flow);
            flow->update = exitMission;
        } else {
            resetMissionProcess(flow);
            flow->update = finishMission;
        }
        break;

    case 10000:
        CHECK_EXIT_MUSIC(10100, 10050);
    case 10001:
        if (closeMusic())
            flow->phase = 10100;
        break;
    case 10050:
        if (musicState() != MusicIdle)
            break;
        flow->phase = 10100;
        break;
    case 10100:
        stopFootprints();
        stopMissionTimer();
        RELEASE_PLAYERS();
    case 10101:
        RELEASE_STAGE();
        break;
    case 10102:
        stopBodyContacts();
        releaseCollision();
        ++flow->phase;
        break;
    case 10103:
        releaseMissionScene(currentStage);
        releaseScene(1);
        ++flow->phase;
        break;
    case 10104:
        checkEffectVolumes(0, 0, 0);
        ++flow->phase;
        break;
    case 10105:
        ++flow->phase;
        break;
    case 10106:
        if (sessionWasInterrupted()) {
            setSessionInterruption(0);
            returnToTitle(data);
            flow->update = updateSessionMenu;
            flow->phase = 11;
            returningToLobby = 1;
        } else {
            flow->retries = 0;
            returnToTitle(data);
        }
        break;
    }
}
