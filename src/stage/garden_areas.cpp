#include "area_lights.h"
#include "camera_control.h"
#include "continue.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "stage_transition.h"

DATA_SECTION unsigned stage4DrawMasks[16] = {
    ~0u, 0x94, 0x95, 0x37, 0x23, 0xa6, 0x55, 0x51, 0x8c, 0xe, 0x1b, 0x17, 0x95, 0xd, 0xa6, 0x8c
};

DATA_SECTION unsigned stage4AreaMasks[16] = {
    ~0u, 0xe, 0xe, 0x1e, 0x403c, 0x4160, 0x40e0, 0x20c0,
    0xa320, 0xa700, 0xe00, 0x1c00, 0x1800, 0xa380, 0x4030, 0xa320
};

DATA_SECTION int stage5Room = 0;
DATA_SECTION unsigned stageEventMask = 0;
extern unsigned stage5AreaMasks[18];

#define DRAW_READY(slot, mode) \
    if ((loadedAreas[slot] & AreaReady) && areaDrawMeshes[slot]) \
        submitModelNode(&areaDrawNodes[slot], mode)

void updateStage4Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    stageViewMode = 0;
    buildViewBoxes(5000.0f, 5);
    currentArea = stageArea(focus, 0);
    lightSet = stageArea(focus, 1);
    if (lightSet == -1)
        lightSet = 0;
    if (!(missionFlags & 1)) {
        areaLights.count = 0;
        for (i = 0; i < stage4LightSets[lightSet].count; ++i)
            selectAreaLights(&areaLights, focus, &stage4LightGroups[stage4LightSets[lightSet].groups[i]]);
        applyAreaLights();
    }
    activeAreaMask = stage4AreaMasks[lightSet];
    drawMask = stage4DrawMasks[lightSet];
    checkAreaTransition(currentArea);
    requestArea(currentArea - 1);
    if (missionFlags & 2) {
        DRAW_READY(2, 0);
        DRAW_READY(7, 0x7001);
        return;
    }
    for (i = 0; i < 4; ++i) {
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask)) {
            if (!areaDrawModes[i]) {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0);
            } else if (areaDrawModes[i] == 3) {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7001);
            } else {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7000);
            }
        }
    }
}

#define DRAW_VISIBLE(slot, mode) \
    if ((loadedAreas[slot] & AreaReady) && (drawMask & (1 << slot)) && areaDrawMeshes[slot]) \
        submitModelNode(&areaDrawNodes[slot], mode)

void updateStage5Area(Vec4 *focus)
{
    int i;
    unsigned drawMask;
    stageViewMode = 0;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & ReplaceStageAreas) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage5AreaChanges[0])) {
                stageEventFlags |= 0x40;
                setPlayerControlLock(0);
            }
            return;
        }
    }
    currentArea = stageArea(&mission->player->position, (signed char)stage5AreaLayer);
    if (stage5LastArea != currentArea) {
        stage5LastArea = currentArea;
        stage5EnteredArea = currentArea;
    } else {
        stage5EnteredArea = 0;
    }
    stage5Room = stageArea(&mission->player->position, 1);
    if (!stageLayout) {
        if ((missionFlags & 2) && (stage5Room == 4 || stage5Room == 5) && stageEventIndex > 1)
            drawMask = 0x11;
        else
            drawMask = stage5DrawTable[stage5Room];
        checkAreaTransition(stageArea(focus, 4));
    } else if (stageLayout == 1) {
        if ((stage5Room == 4 || stage5Room == 5) && stageEventIndex > 0)
            drawMask = 0x11;
        else
            drawMask = stage5DrawTable[stage5Room];
        checkAreaTransition(stageArea(focus, 5));
    } else {
        drawMask = stage5DrawTable[stage5Room];
        checkAreaTransition(stageArea(focus, 5));
    }
    requestArea(currentArea - 1);
    areaLights.count = 0;
    if (!(missionFlags & 1)) {
        for (i = 0; i < stage5LightSets[stage5Room].count; ++i)
            selectAreaLights(&areaLights, focus, &stage5LightGroups[stage5LightSets[stage5Room].groups[i]]);
        applyAreaLights();
    }
    // Fixed flames still see the previous frame's mask.
    updateStage5Flames();
    stageEventMask = 1 << stageEventIndex;
    activeAreaMask = stage5AreaMasks[stage5Room];
    if (missionFlags & 2) {
        DRAW_READY(0, 0);
        DRAW_READY(4, 0x7001);
        activeAreaMask = 0x30;
        return;
    }
    if ((missionFlags & 1) && !stageLayout && stageEventIndex == 2) {
        DRAW_READY(1, 0);
        return;
    }
    DRAW_VISIBLE(0, 0);
    DRAW_VISIBLE(1, 0);
    DRAW_VISIBLE(2, 0);
    DRAW_VISIBLE(3, 0);
    DRAW_VISIBLE(4, 0x7001);
    DRAW_VISIBLE(5, 0x7001);
}

#undef DRAW_VISIBLE
#undef DRAW_READY
