#include "area_lights.h"
#include "camera_control.h"
#include "continue.h"
#include "controller.h"
#include "enemy.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "mission_event.h"
#include "player_camera.h"
#include "screen.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "stage_transition.h"

DATA_SECTION unsigned stage8DrawMasks[] = {
    ~0u, 3, 4, 11, 14, 7, 5, 2, 7, 13, 7, 6
};
DATA_SECTION unsigned stage8AreaMasks[] = {
    ~0u, 0x102, 0xd04, 0x218, 0x38, 0x70, 0x60, 0x80, 0x906, 0x608, 0xe04, 0xd04
};
DATA_SECTION Vec4 stage8Arrivals[] = {{4627, -2605.5f, -10004, -0.090389f}};

DATA_SECTION unsigned stage9DrawMasks[] = {~0u, 0x19, 0xb, 0x51, 0x2e, 0x66, 0x70, 0x25, 5, 1};
DATA_SECTION unsigned stage9OpeningMask = 9;
DATA_SECTION unsigned stage9EventMasks[] = {1, 1, 9, 2, 2};
DATA_SECTION unsigned stage9AreaMasks[] = {~0u, 0xe, 0x1e, 0x4e, 0xf4, 0xfc, 0xf8, 0x1f0, 0x180, 0x200};
DATA_SECTION LightPreset stage9BossLight = {1500, -1035, -940, 100, 0, 0, 1, 1, 0, 0};

DATA_SECTION signed char stage9SwapReady = 0;
DATA_SECTION int stage9RemoveTypes[2][7] = {
    {23, 55, 56, 64, 71, -1, 0}, {23, 55, 56, 64, 72, -1, 0}
};

void selectSky(int index);
void createStage9BossEffect();

#define DRAW_SLOTS(count) \
    for (i = 0; i < count; ++i) { \
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask) && areaDrawMeshes[i]) \
            submitModelNode(&areaDrawNodes[i], 0); \
    }

signed char checkStage8Transition()
{
    if (currentArea == 40 && actorFacing(playerActors[0]) == 3)
        return beginAreaTransition(30, 0, 1);
    return 0;
}

void relocateStage8Player()
{
    mission->player->cameraMode = RebaseCamera;
    mission->player->stagePosition.x = stage8Arrivals[areaChangeIndex].x;
    mission->player->stagePosition.y = stage8Arrivals[areaChangeIndex].y;
    mission->player->stagePosition.z = stage8Arrivals[areaChangeIndex].z;
    mission->player->lighting.rotation.y = wrapAngle(stage8Arrivals[areaChangeIndex].w);
    copyVector(&mission->player->previousPosition, &mission->player->stagePosition);
    copyVector(&mission->player->lighting.position, &mission->player->stagePosition);
    copyVector(&mission->player->position, &mission->player->stagePosition);
    stageEventFlags = 0;
    setPlayerControlLock(0);
}

void updateStage8Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask = ~0u;
    resetAreaDraws();
    stageViewMode = 0;
    stageView = 1;
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        DRAW_SLOTS(4)
        return;
    }
    if (missionFlags & ReplaceStageAreas) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage8AreaChanges[areaChangeIndex])) {
                relocateStage8Player();
                controllerFlags = 1;
                stageEventFlags |= 0x200;
            }
            return;
        }
    }
    currentArea = stageArea(focus, 0);
    if (!checkStage8Transition()) {
        checkAreaTransition(currentArea);
        requestArea(currentArea - 1);
    }
    lightSet = stageArea(focus, 1);
    activeAreaMask = stage8AreaMasks[lightSet];
    areaLights.count = 0;
    for (i = 0; i < stage8LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage8LightGroups[stage8LightSets[lightSet].groups[i]]);
    applyAreaLights();
    updateStage8Flames();
    drawMask = stage8DrawMasks[lightSet];
    DRAW_SLOTS(4)
    if (!(missionFlags & 1) && stageEventIndex) {
        if ((loadedAreas[4] & AreaReady) && areaDrawMeshes[4])
            submitModelNode(&areaDrawNodes[4], 0);
    }
}

signed char checkStage9Transition()
{
    if (stageEventFlags & 0x200)
        return 0;
    if (currentArea == 40 && actorFacing(playerActors[0]) == 2)
        return beginAreaTransition(30, 0, 16);
    return 0;
}

// The upper bound is the first layout's stage 9 count for both lists.
void dismissStage9Actors()
{
    Actor *hero = 0, *actor = 0, *target = 0;
    int setup;
    int i, j;
    if (!playerActors[0])
        return;
    hero = playerActors[0];
    setup = stageLayout;
    i = 0;
    do {
        if (stage9RemoveTypes[setup][i] < 0)
            return;
        j = 0;
        do {
            actor = stageActors.actors[j];
            if (actor && actor->type->character == stage9RemoveTypes[setup][i])
                actor->removeRequested = 1;
            ++j;
        } while (j < stageEnemyCounts[0][0][9]);
        ++i;
    } while (i < 6);
}

int stage9SwapPending()
{
    switch (stageLayout) {
    case 0:
        if (eventRoute[0] == 1) {
            if (stageEventFlags & 8) {
                setPlayerControlLock(1);
                if (!areaFadeFrames)
                    return 1;
                if (!(gameFlags & GamePaused))
                    --areaFadeFrames;
            }
        } else {
            if (stageEventIndex != 4)
                return 0;
            if (eventState != 2)
                return 0;
            return 1;
        }
        break;
    default:
        if (stageEventFlags & 2) {
            setPlayerControlLock(1);
            if (!areaFadeFrames)
                return 1;
            if (!(gameFlags & GamePaused))
                --areaFadeFrames;
        }
    }
    return 0;
}

#define DRAW_STAGE9_EVENT() \
    if (!stageLayout) \
        drawMask = stage9OpeningMask; \
    else if (stageLayout == 1) \
        drawMask = stage9EventMasks[stageEventIndex]; \
    else \
        drawMask = ~0u; \
    DRAW_SLOTS(8)

void updateStage9SwapArea(Vec4 *focus)
{
    int i;
    unsigned drawMask;
    resetAreaDraws();
    stageViewMode = 0;
    stageView = 1;
    buildViewBoxes(5000.0f, 5);
    if (gameFlags & GamePaused) {
        if (stageSlotIndex == 8) {
            DRAW_STAGE9_EVENT()
        }
        return;
    }
    switch ((int)stageSlotIndex) {
    case 0:
        gameFlags |= 0x1800000;
        controllerFlags = 1;
        dismissStage9Actors();
        ++stageSlotIndex;
        break;
    case 1: case 2: case 3: case 4: case 5:
        ++stageSlotIndex;
        break;
    case 6:
        stage9SwapReady = 0;
        startStage9Swap(&stage9SwapReady);
        ++stageSlotIndex;
        break;
    case 7:
        if (!stage9SwapReady)
            return;
        gameFlags &= ~0x1800000;
        stageEventFlags |= 0x100;
        ++stageSlotIndex;
        break;
    case 8:
        DRAW_STAGE9_EVENT()
    }
}

int getStageSwapCount()
{
    return stageSwapCount;
}

void updateStage9Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    stageViewMode = 0;
    stageView = 1;
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        DRAW_STAGE9_EVENT()
        return;
    }
    if (stage9SwapPending()) {
        stageSlotIndex = 0;
        updateStageArea = updateStage9SwapArea;
        startFade(0, ToBlack);
        ++stageSwapCount;
        return;
    }
    if (missionFlags & ReplaceStageAreas) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage9AreaChanges[areaChangeIndex])) {
                relocatePlayer(&stage9Arrivals[areaChangeIndex], 0, 1);
                controllerFlags = 1;
                createStage9BossEffect();
                selectSky(3);
                stageEventFlags |= 0x200;
            }
            return;
        }
    }
    currentArea = stageArea(focus, 0);
    if (!checkStage9Transition()) {
        if (currentArea == 6) {
            if (stageLayout != 1)
                currentArea = 0;
            else if (eventState != 2)
                currentArea = 0;
        }
        checkAreaTransition(currentArea);
        requestArea(currentArea - 1);
    }
    if (playerActors[0]->areaLayer == 1)
        lightSet = stageArea(focus, 2);
    else
        lightSet = stageArea(focus, 1);
    activeAreaMask = stage9AreaMasks[lightSet];
    updateStage9Flames();
    if (lightSet == 9) {
        areaLights.count = 1;
        areaLights.entries[0].preset = &stage9BossLight;
    } else {
        areaLights.count = 0;
    }
    for (i = 0; i < stage9LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage9LightGroups[stage9LightSets[lightSet].groups[i]]);
    applyAreaLights();
    if (missionFlags & 2)
        drawMask = 1;
    else
        drawMask = stage9DrawMasks[lightSet];
    DRAW_SLOTS(8)
}

#undef DRAW_STAGE9_EVENT
#undef DRAW_SLOTS
