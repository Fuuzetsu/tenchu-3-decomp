#include "area_update.h"
#include "bamboo.h"
#include "camera_control.h"
#include "continue.h"
#include "controller.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "player_camera.h"
#include "screen.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"

DATA_SECTION unsigned stage1DrawMasks[] = {
    1, 5, 7, 13, 6, 0x3e, 0x2e, 0x8b, 0xcc, 0x31, 0x32, 0x11, 3, 6, 3, 3, 5, 14, 0x83, 1, 2, 1, 1
};
DATA_SECTION unsigned stage1AreaMasks[] = {
    ~0u, 0x8e, 0x4008e, 0x2001e, 0x38, 0x470, 0x20560, 0x40086, 0x40160, 0xe00, 0x670,
    0x1a00, 0x103800, 0x117000, 0x18e000, 0x19c000, 0x19a000, 0x20048, 0x40186,
    0x19c000, 0x117000, ~0u, ~0u
};
DATA_SECTION StageBox stage1DrawBox = {6100, 6950, -1770, -10000, -17600, -21420};
DATA_SECTION Vec4 stage1Arrival = {23726, -600, -11690, 2.246969f};
DATA_SECTION Vec4 stage1EnemyArrivals[] = {
    {22823, -600, -10900, 0}, {21705, -600, -11485, 0}, {22128, -600, -10912, 0},
    {22128, -600, -10912, 0}, {22823, -600, -10900, 0}, {21705, -600, -11485, 0},
    {21705, -600, -11485, 0}, {22128, -600, -10912, 0}, {22823, -600, -10900, 0}
};

void relocateNearbyEnemies(const Vec4 *arrivals)
{
    for (int i = 0; i < 3; ++i) {
#define NEARBY stageActors.nearbyEnemies[0][i]
        if (!NEARBY)
            continue;
        if (NEARBY->alertState != 8)
            continue;
        copyVector(&NEARBY->stagePosition, &arrivals[randomBelow(2)]);
        NEARBY->lighting.rotation.y = wrapAngle(NEARBY->stagePosition.w);
        NEARBY->stagePosition.w = 1;
        copyVector(&NEARBY->previousPosition, &NEARBY->stagePosition);
        copyVector(&NEARBY->lighting.position, &NEARBY->stagePosition);
        copyVector(&NEARBY->position, &NEARBY->stagePosition);
#undef NEARBY
        // Only the first two entries in each group of three are sampled.
        arrivals += 3;
    }
}

signed char checkStage1Transition()
{
    switch (currentArea) {
    case 41:
        if (actorFacing(playerActors[0]) == 3)
            return beginAreaTransition(30, 0, 2);
    }
    return 0;
}

void relocateStage1Player()
{
    mission->player->cameraMode = RebaseCamera;
    mission->player->stagePosition.x = FLOAT_COMPONENT(stage1Arrival.x);
    mission->player->stagePosition.y = FLOAT_COMPONENT(stage1Arrival.y);
    mission->player->stagePosition.z = FLOAT_COMPONENT(stage1Arrival.z);
    mission->player->lighting.rotation.y = wrapAngle(stage1Arrival.w);
    copyVector(&mission->player->previousPosition, &mission->player->stagePosition);
    copyVector(&mission->player->lighting.position, &mission->player->stagePosition);
    copyVector(&mission->player->position, &mission->player->stagePosition);
    stageEventFlags = 0;
    stageEventFlags |= 0x20;
    controllerFlags = 1;
    setPlayerControlLock(0);
    relocateNearbyEnemies(stage1EnemyArrivals);
}

unsigned stage1VisibleSlots(signed char room)
{
    switch (room) {
    case 5:
        if (!testPlayerBox(&stage1DrawBox, 0))
            return 0x2e;
    }
    return stage1DrawMasks[room];
}

void updateStage1Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    stageView = 0;
    stageViewMode = 0;
    if (missionFlags & 1) {
        DRAW_READY(0, 0);
        DRAW_READY(1, 0);
        DRAW_READY(2, 0);
        return;
    }
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage1AreaChanges[areaChangeIndex]))
                relocateStage1Player();
            return;
        }
    }
    currentArea = stageArea(focus, 0);
    if (!checkStage1Transition()) {
        checkAreaTransition(currentArea);
        requestArea(currentArea - 25);
    }
    lightSet = stageArea(&mission->player->position, 2);
    updateBamboo();
    areaLights.count = 0;
    if (missionFlags & 2) {
        for (i = 0; i < stage1LightSets[1].count; ++i)
            selectAreaLights(&areaLights, focus, &stage1LightGroups[stage1LightSets[1].groups[i]]);
        activeAreaMask = ~0u;
        drawMask = 1;
    } else {
        for (i = 0; i < stage1LightSets[0].count; ++i)
            selectAreaLights(&areaLights, focus, &stage1LightGroups[stage1LightSets[0].groups[i]]);
        activeAreaMask = stage1AreaMasks[lightSet];
        drawMask = stage1VisibleSlots(lightSet);
    }
    applyAreaLights();
    for (i = 0; i < 8; ++i) {
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask)) {
            switch (areaDrawModes[i]) {
            case 0:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0);
                break;
            case 1: case 2:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7000);
                break;
            case 3:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7001);
            }
        }
    }
}

DATA_SECTION unsigned stage2DrawMasks[] = {
    ~0u, 0xc3, 0xc7, 0x4e, 0x2c, 0xc3, 0xc3, 0xb5, 0xc, 0xb9, 0xb9, 0x4e,
    0xd, 0xa9, 0x46, 0x46, 0xb4, 0x1c, 0xb, 0xe9, 0xc, 1, 1, 1
};
DATA_SECTION unsigned stage2AreaMasks[] = {
    ~0u, 6, 0x10001e, 0x10001c, 0x10201c, 0x6060, 0x4860, 0x30680, 0xf0700, 0xd0700, 0xd0780, 0xc0f00,
    0x1000, 0x2030, 0x1c040, 0x3c040, 0xf8180, 0xf8180, 0xc0f00, 0xe0f00, 0x10001c, ~0u, ~0u, ~0u
};
DATA_SECTION Vec4 stage2EnemyArrivals[] = {
    {5606, -110, -352, 1.28215f}, {5453, -110, -341, 0.605341f}, {5301, -110, -336, 0.58853f},
    {5987, -110, -553, 1.271608f}, {6036, -110, -785, 2.322545f}, {5987, -110, -553, 1.271608f},
    {5726, -110, -352, 1.736701f}, {5573, -110, -341, 2.742039f}, {5421, -110, -336, 2.6995f}
};

extern unsigned stageEventMask;
extern LightPreset stage2Group1[1];
void selectSky(int index);
int thunderFlashActive();

signed char checkStage2Transition()
{
    switch (currentArea) {
    case 41:
        if (stageLayout || (!stageLayout && stageEventIndex == 2)) {
            if (actorFacing(playerActors[0]) == 3)
                return beginAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 0, 0);
        }
    }
    return 0;
}

void updateStage2Storm(Vec4 *focus)
{
    signed char room;
    resetAreaDraws();
    stageViewMode = 0;
    buildViewBoxes(5000.0f, 5);
    stageEventMask = 1 << stageEventIndex;
    if (missionFlags & 1) {
        activeAreaMask = 0x1000;
        fixedFlameCounts[0] = 0;
        fixedFlameCounts[1] = 0;
        fixedFlameCounts[2] = 8;
    } else {
        room = stageArea(&mission->player->position, 1);
        activeAreaMask = stage2AreaMasks[room];
        areaLights.count = 0;
        selectAreaLights(&areaLights, focus, &stage2LightGroups[stage2LightSets[room].groups[0]]);
        applyAreaLights();
        fixedFlameCounts[0] = 0;
        fixedFlameCounts[1] = 0;
        fixedFlameCounts[2] = 8;
    }
    if (!thunderFlashActive()) {
        if (areaDrawMeshes[1])
            submitModelNode(&areaDrawNodes[1], 0);
    } else {
        if (areaDrawMeshes[2])
            submitModelNode(&areaDrawNodes[2], 0);
    }
    if (areaDrawMeshes[0])
        submitModelNode(&areaDrawNodes[0], 0);
}

void updateStage2Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        if (!stageLayout && !stageEventIndex) {
            DRAW_READY(0, 0);
            DRAW_READY(1, 0);
            DRAW_READY(6, 0);
            DRAW_READY(7, 0);
            return;
        }
        DRAW_READY(1, 0);
        DRAW_READY(2, 0);
        DRAW_READY(3, 0);
        DRAW_READY(6, 0);
        return;
    }
    if (missionFlags & ReplaceStageAreas) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage2AreaChanges[areaChangeIndex])) {
                if (!areaChangeIndex) {
                    selectSky(1);
                    loadLight(1, stage2Group1);
                    updateStageArea = updateStage2Storm;
                    stageEventFlags |= 0x100;
                    controllerFlags = 1;
                    setPlayerControlLock(0);
                    if (stageLayout)
                        relocateNearbyEnemies(stage2EnemyArrivals);
                } else {
                    relocatePlayer(&stage2Arrivals[areaChangeIndex - 1], 1, 1);
                    if (!stageLayout)
                        stageEventFlags |= 16;
                }
            }
            return;
        }
    }
    if (playerActors[0]->areaLayer == 1) {
        stageView = 1;
        currentArea = stageArea(focus, 0);
        lightSet = stageArea(focus, 1);
    } else {
        stageView = 0;
        currentArea = stageArea(focus, 2);
        lightSet = stageArea(focus, 3);
    }
    activeAreaMask = stage2AreaMasks[lightSet];
    if (!checkStage2Transition()) {
        checkAreaTransition(currentArea);
        requestArea(currentArea - 1);
    }
    areaLights.count = 0;
    for (i = 0; i < stage2LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage2LightGroups[stage2LightSets[lightSet].groups[i]]);
    applyAreaLights();
    if (activeAreaMask & 0x40200) {
        fixedFlameCounts[0] = 0;
        fixedFlameCounts[1] = 6;
    } else {
        fixedFlameCounts[0] = 17;
        fixedFlameCounts[1] = 0;
    }
    fixedFlameCounts[2] = 0;
    drawMask = stage2DrawMasks[lightSet];
    stageViewMode = 0;
    stageEventMask = 1 << stageEventIndex;
    for (i = 0; i < 8; ++i) {
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask)) {
            switch (areaDrawModes[i]) {
            case 0:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0);
                break;
            case 1:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7000);
                break;
            case 2:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0);
                break;
            case 3:
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7001);
            }
        }
    }
}
