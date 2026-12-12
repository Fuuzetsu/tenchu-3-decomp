#include "stage_transition.h"
#include "camera_control.h"
#include "continue.h"
#include "linkage.h"
#include "resource.h"
#include "screen.h"
#include "stage.h"
#include "stage_maps.h"

DATA_SECTION int replacementArea = 0;
DATA_SECTION unsigned short replacementStep = 0;
DATA_SECTION signed char heightChangeReady = 0;
DATA_SECTION int replacementHeight = 0;
DATA_SECTION int heightChangeStep = 0;

int replaceStageAreas(AreaReplacement *change)
{
    if (!(missionFlags & ReplacingStageData)) {
        missionFlags |= ReplacingStageData;
        replacementStep = 0;
    }
    switch (replacementStep) {
    case 0:
        if (!waitForAreaLoads())
            return 0;
        for (replacementArea = 0; replacementArea < 8; ++replacementArea)
            loadedAreas[replacementArea] = EmptyArea;
        replacementArea = 0;
        ++replacementStep;
    case 1:
        areaLoadStep = 0;
        pendingGeometry = &change->areas[replacementArea];
        ++replacementStep;
    case 2:
        if (!loadAreaGeometry())
            return 0;
        ++replacementArea;
        if (replacementArea >= change->count) {
            missionFlags &= ~ReplacingStageData;
            missionFlags |= AreaFadePending;
            return 1;
        }
        replacementStep = 1;
    }
    return 0;
}

// A height change reuses the original allocation in each slot.
int replaceStageHeights(HeightChange *change)
{
    if (!(missionFlags & ReplacingStageData)) {
        missionFlags |= ReplacingStageData;
        heightChangeStep = 0;
        replacementHeight = 0;
    }
    switch (heightChangeStep) {
    case 0:
        heightChangeReady = 0;
        ++heightChangeStep;
    case 1:
        if (readResource(heightMapPaths[currentStage],
                         heightMaps[change->replacements[replacementHeight].slot],
                         change->replacements[replacementHeight].offset,
                         change->replacements[replacementHeight].bytes, &heightChangeReady) <= 0)
            return 0;
        ++heightChangeStep;
        break;
    case 2:
        if (!heightChangeReady)
            return 0;
        ++replacementHeight;
        if (replacementHeight >= change->count) {
            missionFlags &= ~(ReplacingStageData | ReplaceStageHeights);
            return 1;
        }
        // The increment is local. The caller supplies the list again.
        ++change;
        heightChangeStep = 0;
    }
    return 0;
}

int finishAreaTransition()
{
    gameFlags &= ~0x1800000;
    if (!fadeComplete())
        return 0;
    missionFlags &= ~(AreaFadePending | ReplaceStageAreas);
    setPlayerControlLock(0);
    timerFlags &= ~1;
    return 1;
}

void relocatePlayer(const Vec4 *destination, int fade, int resetCamera)
{
    mission->player->cameraMode = RebaseCamera;
    copyVector(&mission->player->stagePosition, destination);
    mission->player->stagePosition.w = 1.0f;
    mission->player->lighting.rotation.y = wrapAngle(destination->w);
    copyVector(&mission->player->previousPosition, &mission->player->stagePosition);
    copyVector(&mission->player->lighting.position, &mission->player->stagePosition);
    copyVector(&mission->player->position, &mission->player->stagePosition);
    if (resetCamera)
        resetCameraController(cameraControllers[0], &playerActors[0]->stagePosition,
                              playerActors[0]->lighting.rotation.y, 0);
    if (fade)
        startFade((gameFlags & Timing50Hz) ? 25 : 30, FromBlack);
    stageEventFlags = 0;
}

DATA_SECTION unsigned short stageEventFlags = 0;

void relocateStage0Player()
{
    switch (stageEventFlags) {
    case 0x10:
        relocatePlayer(&stage0Arrivals[1], 1, 0);
        break;
    case 0x20:
        relocatePlayer(&stage0Arrivals[0], 1, 0);
        break;
    case 0x40:
        relocatePlayer(&stage0Arrivals[2], 1, 0);
        break;
    case 0x80:
        relocatePlayer(&stage0Arrivals[3], 1, 0);
        break;
    case 0x200:
        relocatePlayer(&stage0Arrivals[4], 1, 0);
        break;
    case 0x400:
        relocatePlayer(&stage0Arrivals[5], 1, 0);
        break;
    case 0x800:
        relocatePlayer(&stage0Arrivals[6], 1, 0);
        break;
    default:
        relocatePlayer(&stage0Arrivals[7], 1, 0);
    }
    missionFlags |= AreaFadePending;
}
