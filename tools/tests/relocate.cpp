#include "camera_control.h"
#include "continue.h"
#include "controller.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"
#include "stage_resources.h"
#include <cassert>
#include <cstring>
#include <initializer_list>

Actor *playerActors[2];
CameraController *cameraControllers[2];
unsigned controlLocks, missionFlags, timerFlags;
unsigned short controllerFlags;

extern int fadeFrames, fades;
extern FadeMode lastFade;
static int ready, cameraResets, prepareCalls, playCalls;
static unsigned short lastTrack;

int fadeComplete() { return ready; }

int loadLoopingMusic(unsigned short track)
{
    ++prepareCalls;
    lastTrack = track;
    return ready;
}

int playMusic(unsigned short track)
{
    ++playCalls;
    lastTrack = track;
    return ready;
}

void resetCameraController(CameraController *control, const Vec4 *position, float heading, int mode)
{
    assert(control == cameraControllers[0] && position == &playerActors[0]->stagePosition);
    assert(heading == playerActors[0]->lighting.rotation.y && !mode);
    ++cameraResets;
}

static void checkIntro(StageIntro intro)
{
    prepareCalls = playCalls = fades = ready = 0;
    setPlayerControlLock(0);
    controllerFlags = 2;
    assert(startStageIntro(0) == 1);
    assert(fades == intro.fade && controllerFlags == !intro.fade);
    assert(controlLocks == (intro.fade ? 0u : 9u) && stageActors.playerLockFlags == !intro.fade);
    if (intro.fade)
        assert(fadeFrames == intro.frames && lastFade == intro.mode);
    assert(startStageIntro(1) == !intro.music && startStageIntro(2) == !intro.music);
    assert(prepareCalls == intro.music && playCalls == intro.music);
    ready = 1;
    assert(startStageIntro(1) == 1 && startStageIntro(2) == 1);
    if (intro.music)
        assert(lastTrack == intro.track && prepareCalls == 2 && playCalls == 2);
    assert(!startStageIntro(3));
}

void checkRelocation()
{
    for (currentStage = 0; currentStage < 31; ++currentStage) {
        for (stageLayout = 0; stageLayout < 4; ++stageLayout) {
            int index = stageLayout % 3;
            if (currentStage < 10)
                checkIntro(missionIntros[currentStage][index]);
            else if (currentStage >= 29)
                checkIntro(bonusIntros[currentStage - 29][index]);
            else
                checkIntro(otherIntros[currentStage - 10 + (currentStage == 26 && stageLayout != 0)]);
        }
    }
    static CameraController camera;
    cameraControllers[0] = &camera;
    Actor *actor = playerActors[0] = mission->player;
    const int events[] = {0x20, 0x10, 0x40, 0x80, 0x200, 0x400, 0x800, 0};
    for (unsigned timing : {0u, (unsigned)Timing50Hz}) {
        gameFlags = timing;
        for (int i = 0; i < 8; ++i) {
            stageEventFlags = events[i];
            missionFlags = ReplaceStageAreas;
            timerFlags = 3;
            setPlayerControlLock(1);
            relocateStage0Player();
            assert(actor->cameraMode == RebaseCamera && !stageEventFlags && !cameraResets);
            Vec4 expected = stage0Arrivals[i];
            assert(actor->lighting.rotation.y == wrapAngle(expected.w));
            expected.w = 1;
            for (auto pos : {&actor->position, &actor->stagePosition, &actor->previousPosition, &actor->lighting.position})
                assert(!memcmp(pos, &expected, sizeof(expected)));
            assert(lastFade == FromBlack && fadeFrames == (timing ? 25 : 30));
            gameFlags |= 0x1800000;
            ready = 0;
            assert(!finishAreaTransition() && gameFlags == timing && controlLocks == 9);
            assert(timerFlags == 3 && missionFlags == (ReplaceStageAreas | AreaFadePending));
            ready = 1;
            assert(finishAreaTransition() && timerFlags == 2 && !missionFlags && !controlLocks);
            assert(!stageActors.playerLockFlags);
        }
    }
    fades = 0;
    relocatePlayer(stage2Arrivals, 0, 1);
    relocatePlayer(stage9Arrivals, 0, 1);
    relocatePlayer(stage17Arrivals, 0, 1);
    assert(cameraResets == 3 && !fades);
}
