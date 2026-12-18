#include "application.h"
#include "audio.h"
#include "debug_text.h"
#include "dialog.h"
#include "draw_queue.h"
#include "fade.h"
#include "input.h"
#include "lighting.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_frame.h"
#include "model_pool.h"
#include "movie.h"
#include "overlay.h"
#include "paired_effect.h"
#include "pause.h"
#include "player_frame.h"
#include "recorded_frame.h"
#include "save.h"
#include "scene_actor.h"
#include "screen_capture.h"
#include "session_packet.h"
#include "view.h"

extern "C" int __stdcall Present(void *, void *, void *, void *);
extern "C" int abs(int);
extern int modelPacketBank;
void beginInputFrame();
int tryPauseEffect(int id, unsigned short left, unsigned short right);

DATA_SECTION int renderBank = 0;
DATA_SECTION unsigned short pauseMusicFlags = 0;
DATA_SECTION signed char resetPads = 0;
DATA_SECTION unsigned pauseButtons = 0;
DATA_SECTION int resetHeld = 0;
DATA_SECTION int resetFrame = 0;
DATA_SECTION int pausePlayer = 0;
DATA_SECTION unsigned menuPause = 0;
DATA_SECTION signed char usingPauseEffect = 0;
DATA_SECTION unsigned taskPause = 0;
DATA_SECTION int forcePause = 0;
DATA_SECTION int indicatorDelay = 0;
DATA_SECTION int indicatorFirst = 1;

enum {
    ResetButtons = Start | BlackButton | LeftTrigger | RightTrigger,
    SuppressPause = 0x2000000,
    ShowIndicator = 0x1000000,
    RestartIndicator = 0x800000
};

int GameApplication::render()
{
    int unused = 0;
    modelPacketBank = 0;
    renderBank = 0;
    resetText();
    aimCamera(primaryCamera);
    updatePrimaryView(primaryCamera);
    aimCamera(secondaryCamera);
    updateSecondaryView(secondaryCamera);
    saveModelProjection();

    if (onlineSessionActive() && (getGameMode() == InMission || getGameMode() == 2)) {
        if (isSessionHost())
            recordCameraStart();
        else
            playCameraStart();
    }

    beginInputFrame();
    int allowPause = 0;
    if (getGameMode() == 11) {
        if (!updateMenuSession())
            return 0;
    } else if (getGameMode() == 7) {
        if (!updateMenuSession())
            return 0;
    } else if (getGameMode() == MissionScreen) {
        if (!updateMenuSession())
            return 0;
    } else if (!updateGameSession()) {
        goto tasks;
    }

    if (voiceActive)
        voiceService.pump();
    if (onlineTasksActive)
        onlineTasks.pump();
    updateInput();
    updateSharedInput();
    if (onlineSessionActive() && !allowPause)
        goto tasks;

    resetPads = 0;
    if (gameFlags & SplitScreen)
        pauseButtons = heldButtons[0] | heldButtons[1];
    else
        pauseButtons = heldButtons[0];
    // Each pad has to supply the entire chord, with no additional buttons.
    if (heldButtons[0] == ResetButtons)
        ++resetPads;
    if ((gameFlags & SplitScreen) && heldButtons[1] == ResetButtons)
        ++resetPads;

    if (resetPads && getGameMode() == InMission && !(missionFlags & 0x8000) &&
        !(gameFlags & SuppressPause) && !(gameFlags & GamePaused) && !(controllerFlags & 1)) {
        if (!onlineSessionActive()) {
            if (resetHeld) {
                if (abs(resetFrame - getTimer(TotalFrames)) > 30)
                    changeGameMode(12);
            } else {
                resetHeld = 1;
                resetFrame = getTimer(TotalFrames);
            }
        }
    } else {
        resetHeld = 0;
        switch (getGameMode()) {
        case 0: case TitleScreen: case 2: case InCutscene: case 6: case 7: case ItemScreen:
        case MissionScreen: case 10: case 11: case 14: case 15:
            pauseButtons = 0;
            break;
        case 12:
            pauseButtons = 0;
            break;
        default:
            if (!gameplaySuspended()) {
                pauseButtons = pressedButtons[0];
                if (!(gameFlags & GamePaused) && !(gameFlags & PlayerOneConnected))
                    pauseButtons = Start;
                if (gameFlags & SplitScreen) {
                    pauseButtons |= pressedButtons[1];
                    if (!(gameFlags & GamePaused) && !bothControllersPresent())
                        pauseButtons = Start;
                }
            } else {
                pauseButtons = 0;
            }
        }
        if (sessionConnected)
            pauseButtons = 0;
        if ((missionFlags & 0x8000) || (gameFlags & SuppressPause) || (controllerFlags & 1))
            pauseButtons = 0;

        if (pauseButtons & Start) {
            if (gameFlags & GamePaused) {
                if (!(pressedButtons[pausePlayer] & Start) || messageWindowCount())
                    goto pauseState;
                closePauseMenu();
            } else {
                if ((pressedButtons[0] & Start) || !(gameFlags & PlayerOneConnected))
                    pausePlayer = 0;
                else
                    pausePlayer = 1;
                openPauseMenu();
            }
            gameFlags ^= GamePaused;
            menuPause = gameFlags & GamePaused;
            if (gameFlags & GamePaused) {
                if (!(pauseMusicFlags & 0x8000) && !(controlLocks & 16))
                    pauseMusic();
                if (tryPauseEffect(4, volumeSetting(gameSave.data.effectsVolume), volumeSetting(gameSave.data.effectsVolume)))
                    usingPauseEffect = 1;
                else
                    playOnChannel(4, 0);
            } else {
                if (!(pauseMusicFlags & 0x8000) && !(controlLocks & 16))
                    resumeMusic();
                if (usingPauseEffect) {
                    tryPauseEffect(5, volumeSetting(gameSave.data.effectsVolume), volumeSetting(gameSave.data.effectsVolume));
                    usingPauseEffect = 0;
                } else {
                    playOnChannel(5, 0);
                }
                setDimmer(0);
            }
        }
    }

pauseState:
    taskPause = gameFlags & GamePaused;
tasks:
    clearDynamicLights();
    if (onlineSessionActive()) {
        if (playbackPaused)
            runTasks(GamePaused);
        else if (forcePause && !taskPause)
            runTasks(GamePaused);
        else
            runTasks(taskPause);
    } else {
        if (forcePause && !taskPause)
            runTasks(GamePaused);
        else
            runTasks(taskPause);
    }

    updateAudio();
    drawModelFrame();
    if (onlineSessionActive() && !isSessionHost())
        drawRecordedItems();
    drawFrameEffects();
    if ((gameFlags & GamePaused) && !(gameFlags & SuppressPause))
        drawPauseScreen();

    if (gameFlags & ShowIndicator) {
        if (indicatorDelay > 0) {
            --indicatorDelay;
        } else {
            if (gameFlags & RestartIndicator) {
                indicatorDelay = 0;
                gameFlags &= ~RestartIndicator;
            }
            pulseIndicator(421, 135, 1, indicatorFirst);
            indicatorFirst = 0;
        }
    } else {
        fadeIndicator(421, 135, 1);
        indicatorFirst = 1;
        indicatorDelay = 0;
    }
    ++renderFrame;
    advanceTimers(0, 0, 0);

    if (onlineSessionActive() && (getGameMode() == InMission || getGameMode() == 2)) {
        if (isSessionHost()) {
            recordPlayerFrames();
            recordEnemyFrames();
            recordCameraEnd();
        } else {
            playCameraEnd();
            if (jointPlayback)
                updateJointPlaybackMist();
            else
                resetJointPlaybackMist();
        }
    }

    queueMovie();
    submitDeferredFade();
    submitDeferredIndicator();
    drawWarning();
    captureScreen();
    drawCamouflageCloth();
    drawHistory();
    drawQueue.flush();
    Present(0, 0, 0, 0);
    return 0;
}
