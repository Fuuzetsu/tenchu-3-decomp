#include "area_update.h"
#include "camera_control.h"
#include "camera_data.h"
#include "continue.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "player_camera.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"

DATA_SECTION unsigned stage7DrawMasks[] = {
    ~0u, 0x19, 0x17, 0x2e, 0x2d, 9, 7, 0xd, 0xb, 7, 0xc,
    9, 0x19, 0xd, 1, 6, 0xd, 0xb, 6, 0xb, 7, 0x1b
};
DATA_SECTION unsigned stage7AreaMasks[] = {
    1, 0x201006, 0x20000e, 0x1c, 0xa8038, 0xa8070, 0x2a0e0, 0x102180,
    0x104380, 0x150700, 0x50e00, 0x40c00, 0x201002, 0x20c0, 0x104380,
    0x28070, 0x50c00, 0xa8070, 0x50e00, 0xa8070, 0x104380, 0x201006
};
DATA_SECTION Vec4 stage7Arrivals[] = {
    {2300, -5520, -800, 1.597133f}, {3011, -350, -4667, 0.135883f}
};

signed char checkStage7Transition()
{
    return 0;
}

void relocateStage7Player()
{
    SET_AREA_ARRIVAL(stage7Arrivals);
    stageEventFlags = 0;
    setPlayerControlLock(0);
}

// The two area numbers share a latch. A matching area consumes
// the test even on frames when the player is at a different height.
int stage7HeightTrigger(signed char area, signed char other, unsigned flag, float height)
{
    if (currentArea == area || currentArea == other) {
        if (mission->player->position.y == height) {
            if (!(stage7AreaFlags & flag)) {
                stageEffectFlags |= flag;
                stage7AreaFlags = stageEffectFlags;
            }
        } else {
            stage7AreaFlags &= ~flag;
        }
        return 1;
    }
    stage7AreaFlags &= ~flag;
    return 0;
}

void updateStage7Triggers()
{
    stageEffectFlags &= ~0x1f9ec00;
    if (stage7HeightTrigger(70, -1, 0x400, -650))
        return;
    if (stage7HeightTrigger(74, -1, 0x4000, -1600))
        return;
    if (stage7HeightTrigger(75, 86, 0x8000, -3750))
        return;
    if (stage7HeightTrigger(76, 85, 0x10000, -3750))
        return;
    if (currentArea >= 70 && currentArea <= 77)
        stageEffectFlags |= 1 << (currentArea - 60);
}

void updateStage7Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask = ~0u;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    stageView = 1;
    cameraZone = 0;
    stageViewMode = 0;
    if (missionFlags & 1) {
        activeAreaMask = 0;
        if (stageLayout == 1 && (stageEventIndex == 2 || stageEventIndex == 3)) {
            DRAW_VISIBLE(3, 0);
            DRAW_VISIBLE(6, 0x7001);
            activeAreaMask = 0x1000;
        } else if (!stageLayout) {
            DRAW_VISIBLE(0, 0);
            DRAW_VISIBLE(3, 0);
        } else {
            DRAW_VISIBLE(0, 0);
            DRAW_VISIBLE(1, 0);
            DRAW_VISIBLE(2, 0);
            DRAW_VISIBLE(3, 0);
        }
        updateStage7Flames();
        return;
    }
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage7AreaChanges[areaChangeIndex]))
                relocateStage7Player();
            return;
        }
    }
    lightSet = stage7Area(focus, &playerActors[0]->areaLayer);
    stage7CurrentArea = lightSet;
    drawMask = stage7DrawMasks[lightSet];
    if (missionFlags & 2) {
        if ((!stageLayout && stageEventIndex > 0) || (stageLayout == 1 && stageEventIndex < 2)) {
            activeAreaMask = 0x800;
        } else if (stageEventIndex == 3) {
            activeAreaMask = 0x1000;
            drawMask = 0x48;
        } else {
            activeAreaMask = stage7AreaMasks[lightSet];
        }
    } else {
        if (stageLayout == 1 && stageEventIndex >= 3)
            drawMask |= 0x40;
        activeAreaMask = stage7AreaMasks[lightSet];
    }
    currentArea = stageArea(focus, (signed char)(playerActors[0]->areaLayer - 4));
    if (!checkStage7Transition()) {
        if (!stageLayout) {
            if (currentArea != 100)
                checkAreaTransition(currentArea);
            if (currentArea != 25)
                requestArea(currentArea - 25);
        } else {
            checkAreaTransition(currentArea);
            requestArea(currentArea - 25);
        }
    }
    updateStage7Triggers();
    areaLights.count = 0;
    for (i = 0; i < stage7LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage7LightGroups[stage7LightSets[lightSet].groups[i]]);
    applyAreaLights();
    updateStage7Flames();
    DRAW_VISIBLE(4, 1);
    DRAW_VISIBLE(5, 1);
    DRAW_VISIBLE(0, 0);
    DRAW_VISIBLE(1, 0);
    DRAW_VISIBLE(2, 0);
    DRAW_VISIBLE(3, 0);
    DRAW_VISIBLE(6, 0x7001);
}
