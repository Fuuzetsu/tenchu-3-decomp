#include "area_update.h"
#include "camera_control.h"
#include "linkage.h"
#include "mission_event.h"
#include "player_camera.h"
#include "screen.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_maps.h"
#include "stage_resources.h"

DATA_SECTION unsigned stage0DrawMasks[] = {3, 3, 11, 3, 3};
DATA_SECTION signed char stopStageRain = 0;
extern LightPreset stage0Group1[19], stage0SharedLights[41];

void endStageRain()
{
    stopStageRain = 1;
}

int stage0AlternatePending()
{
    if (stageLayout != 2)
        return 0;
    if (stageEventIndex != 4)
        return 0;
    if (eventState != 2)
        return 0;
    return 1;
}

void updateStage0Alternate(Vec4 *focus)
{
    resetAreaDraws();
    stageViewMode = 1;
    stageView = 0;
    buildViewBoxes(5000.0f, 5);
    switch (stageSlotIndex) {
    case 0:
        ++stageSlotIndex;
    case 1:
        if (!replaceStageAreas(stage0AlternateAreaChanges))
            return;
        missionFlags &= ~(ReplacingStageData | AreaFadePending);
        endStageRain();
        stageEventFlags |= 0x100;
        ++stageSlotIndex;
    case 2:
        DRAW_READY(0, 0);
    }
}

signed char checkStage0Transition()
{
#define CHANGE_AREA(index, flags) beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, index, flags)
    switch ((int)currentArea) {
    case 40:
        return CHANGE_AREA(0, 0x10);
    case 41:
        return CHANGE_AREA(1, 0x20);
    case 42:
        if (actorFacing(playerActors[0]) == 3)
            return CHANGE_AREA(2, 0x40);
        break;
    case 43:
        if (actorFacing(playerActors[0]) == 1)
            return CHANGE_AREA(1, 0x80);
        break;
    case 37:
        if (!(playerActors[0]->stateFlags & 0x20000000))
            break;
        return CHANGE_AREA(3, 0x200);
    case 38:
        if (!actorFacing(playerActors[0]))
            return CHANGE_AREA(3, 0x400);
        break;
    case 39:
        if (actorFacing(playerActors[0]) == 2)
            return CHANGE_AREA(2, 0x800);
        break;
    case 36:
        if (!(playerActors[0]->stateFlags & 0x20000000))
            break;
        return CHANGE_AREA(2, 0x1000);
    }
#undef CHANGE_AREA
    return 0;
}

void setStage0Lights(int mesh)
{
    int i;
    LightPreset *group;
    if (!mesh) {
        group = stage0Group1;
        areaLights.count = 19;
    } else {
        group = stage0SharedLights;
        areaLights.count = 19;
    }
    for (i = 0; i < areaLights.count; ++i)
        areaLights.entries[i].preset = &group[i];
}

void updateStage0Area(Vec4 *focus)
{
    signed char lightSet;
    unsigned drawMask;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    if (stage0AlternatePending()) {
        stageSlotIndex = 0;
        updateStageArea = updateStage0Alternate;
        return;
    }
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (!(missionFlags & ReplaceStageHeights)) {
                if (replaceStageAreas(&stage0AreaChanges[areaChangeIndex])) {
                    missionFlags |= ReplaceStageHeights;
                    missionFlags &= ~AreaFadePending;
                    alternateHeightMap = 0;
                }
            } else {
                if (replaceStageHeights(&stage0HeightChanges[areaChangeIndex])) {
                    alternateHeightMap = heightMaps[3];
                    relocateStage0Player();
                    missionFlags &= ~ReplaceStageHeights;
                    missionFlags |= AreaFadePending;
                }
            }
            return;
        }
    }
    currentArea = stageArea(focus, 0);
    checkStage0Transition();
    activeAreaMask = 1 << (loadedAreas[0] & ~AreaReady);
    drawMask = stage0DrawMasks[loadedAreas[0] & ~AreaReady];
    if (inTowerView())
        stageView = 1;
    else
        stageView = 0;
    if (!(missionFlags & 1)) {
        if (stageView)
            stageViewMode = 1;
        else
            stageViewMode = 0;
        lightSet = loadedAreas[0] & ~AreaReady;
        switch (lightSet) {
        case 0: case 1:
            areaLights.count = 0;
            setStage0Lights(lightSet);
            applyAreaLights();
            break;
        default:
            areaLights.count = 0;
            selectAreaLights(&areaLights, focus, &stage0LightGroups[stage0LightSets[0].groups[0]]);
            applyAreaLights();
        }
    } else {
        if (stageLayout) {
            if (!stageEventIndex)
                stageViewMode = 1;
            else
                stageViewMode = 0;
        } else {
            stageViewMode = 0;
        }
    }
    DRAW_VISIBLE(0, 0);
    DRAW_VISIBLE(1, 0x7001);
    DRAW_VISIBLE(3, 0);
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 1:
            if (stageEventIndex < 1) {
                DRAW_READY(2, 0);
            }
            break;
        case 2:
            if (!stageEventIndex) {
                DRAW_READY(2, 0);
            }
        }
    }
}
