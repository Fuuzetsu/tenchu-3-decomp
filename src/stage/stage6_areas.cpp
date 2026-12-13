#include "area_update.h"
#include "camera_control.h"
#include "continue.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"

DATA_SECTION unsigned stage6DrawMasks[] = {
    ~0u, 0x41, 0x86, 0x86, 0x8b, 0xa, 0xa, 0x26, 0x26, 6, 0x85,
    0x85, 0x14, 0x71, 0x22, 0xc1, 0x81, 1, 0x61, 0x63, 0xc1
};
DATA_SECTION unsigned stage6AreaMasks[] = {
    1, 2, 0x101c, 0x101c, 0x4a018, 0x70, 0x843c0, 0x843c0, 0x84bc0, 0x4780, 0x110600,
    0x10d00, 0x4b01c, 0xcf000, 0x861c0, 0x4a010, 0x110c00, 0x20000, 0x4b000, 0xce080, 0x110c00
};
DATA_SECTION Vec4 stage6Arrivals[] = {
    {4615, -5520, -893, 1.597133f}, {1268, -4600, -3526, -3.0075f},
    {4923, -5520, -1053, -1.578245f}, {1083, -4600, -3725, 0.440958f}
};

signed char stage6PlayerArea(signed char area)
{
    switch ((int)area) {
    case 11:
        if (mission->player->position.y <= -3318 && mission->player->position.y >= -3889)
            return 7;
        break;
    case 12:
        if (mission->player->position.y <= -2700 && mission->player->position.y >= -3200)
            return 9;
        break;
    case 13:
        if (mission->player->position.y <= -3899 && mission->player->position.y >= -4500)
            return 4;
        break;
    case 40:
        if (mission->player->position.y <= -5500 && mission->player->position.y >= -5600)
            return 40;
        return 0;
    }
    return area;
}

void relocateStage6Player()
{
    SET_AREA_ARRIVAL(stage6Arrivals);
    startFade(30, FromBlack);
    stageEventFlags = 0;
    setPlayerControlLock(0);
}

signed char checkStage6Transition()
{
    if (missionFlags == 2)
        return 0;
    switch ((int)currentArea) {
    case 40:
        if (actorFacing(playerActors[0]) == 1)
            return beginAreaTransition(30, 0, 4);
        break;
    case 41:
        if (actorFacing(playerActors[0]) == 2)
            return beginAreaTransition(30, 1, 8);
        break;
    case 42:
        if (actorFacing(playerActors[0]) == 3)
            return beginAreaTransition(30, 2, 16);
        break;
    case 43:
        if (!actorFacing(playerActors[0]))
            return beginAreaTransition(30, 3, 32);
    }
    return 0;
}

void updateStage6Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            DRAW_READY(0, 0);
            break;
        case 1:
            if (!stageEventIndex) {
                DRAW_READY(0, 0);
                DRAW_READY(6, 0x7001);
            }
            if (stageEventIndex) {
                DRAW_READY(0, 0);
            }
            break;
        default:
            if (!stageEventIndex) {
                DRAW_READY(0, 0);
            } else {
                DRAW_READY(0, 0);
                DRAW_READY(6, 0x7001);
            }
        }
        return;
    }
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage6AreaChanges[areaChangeIndex]))
                relocateStage6Player();
            return;
        }
    }
    currentArea = stage6PlayerArea(stageArea(&mission->player->position, 0));
    if (!checkStage6Transition()) {
        checkAreaTransition(currentArea);
        requestArea(currentArea - 1);
    }
    lightSet = stage6Area(focus);
    drawMask = stage6DrawMasks[lightSet];
    activeAreaMask = stage6AreaMasks[lightSet];
    areaLights.count = 0;
    for (i = 0; i < stage6LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage6LightGroups[stage6LightSets[lightSet].groups[i]]);
    applyAreaLights();
    updateStage6Flames();
    for (i = 0; i < 8; ++i) {
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask)) {
            if (areaDrawModes[i] == 3) {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7001);
            } else {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0);
            }
        }
    }
}
