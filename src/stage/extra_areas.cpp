#include "area_lights.h"
#include "camera_control.h"
#include "camera_data.h"
#include "continue.h"
#include "environment.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "mission_event.h"
#include "player_camera.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "stage_transition.h"

struct ViewRegion {
    float minX, maxX, minY, maxZ, minZ;
};

DATA_SECTION ViewRegion towerView = {12004, 12600, -426, -6430, -7212};

int inTowerView()
{
    ViewRegion *box;
    switch (currentArea) {
    case 54:
    case 69:
        cameraZone = 4;
        box = &towerView;
        break;
    default:
        return 0;
    }
    if (mission->player->position.y >= box->minY &&
        mission->player->position.x >= box->minX && mission->player->position.x <= box->maxX &&
        mission->player->position.z <= box->maxZ && mission->player->position.z >= box->minZ)
        return 1;
    return 0;
}

// The tower view follows the player even when another actor is the
// centre of the light search.
void updateStage16Area(Vec4 *focus)
{
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    currentArea = stageArea(&mission->player->position, 0);
    if (areaDrawMeshes[0])
        submitModelNode(&areaDrawNodes[0], 0);
    if (areaDrawMeshes[1])
        submitModelNode(&areaDrawNodes[1], 0x7001);
    if (inTowerView())
        stageView = 1;
    else
        stageView = 0;
    if (stageView == 1)
        stageViewMode = 1;
    else
        stageViewMode = 0;
    areaLights.count = 0;
    selectAreaLights(&areaLights, focus, &stage16LightGroup);
    applyAreaLights();
}

DATA_SECTION unsigned stage17DrawMasks[6] = {~0u, 0xb5, 0xb5, 0x3d, 0x6e, 0x11};

signed char checkStage17Transition()
{
    switch (currentArea) {
    case 25:
        if (!actorFacing(playerActors[0]))
            return beginAreaTransition(30, 0, 16);
    }
    return 0;
}

void updateStage17Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    buildViewBoxes(5000.0f, 5);
    stageViewMode = 0;
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (replaceStageAreas(&stage17AreaChanges[areaChangeIndex]))
                relocatePlayer(&stage17Arrivals[areaChangeIndex], 1, 1);
            return;
        }
    }
    currentArea = stageArea(focus, 0);
    lightSet = stageArea(focus, 1);
    if (!checkStage17Transition()) {
        // No streaming requests on this stage.
    }
    drawMask = stage17DrawMasks[lightSet];
    if (lightSet >= 2 && lightSet <= 5)
        stageView = 1;
    else
        stageView = 0;
    areaLights.count = 0;
    if (lightSet == 5) {
        fixedFlameCounts[0] = 16;
        fixedFlameCounts[1] = 0;
        fixedFlameCounts[2] = 4;
        lightSet = 1;
    } else {
        fixedFlameCounts[0] = 0;
        fixedFlameCounts[1] = 4;
        fixedFlameCounts[2] = 0;
        lightSet = 0;
    }
    for (i = 0; i < stage17LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage17LightGroups[stage17LightSets[lightSet].groups[i]]);
    applyAreaLights();
    for (i = 0; i < 8; ++i) {
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask)) {
            if (areaDrawModes[i] == 2) {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0x7000);
            } else {
                if (areaDrawMeshes[i])
                    submitModelNode(&areaDrawNodes[i], 0);
            }
        }
    }
}

void updateStage18Area(Vec4 *focus)
{
    submitModelNode(&areaDrawNodes[0], 0);
    stageViewMode = 0;
    resetAreaDraws();
}

DATA_SECTION StageBox stage26Exit = {8400, 8550, 0, -300, -10600, -10750};
extern unsigned char hideOverlay;
void selectSky(int index);

void recordMissionTime(int player)
{
    missionStats[player].time = getTimer(MissionFrames);
}

void updateStage26Area(Vec4 *focus)
{
    signed char flags;
    resetAreaDraws();
    stageViewMode = 0;
    hideOverlay = 1;
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        if (!stageLayout) {
            if (!stageEventIndex) {
                if (!(missionFlags & 0x200)) {
                    missionFlags |= 0x200;
                    setEnvironment(150);
                }
                if (areaDrawMeshes[2])
                    submitModelNode(&areaDrawNodes[2], 0);
            } else {
                if (!(missionFlags & 0x200)) {
                    missionFlags |= 0x200;
                    setEnvironment(152);
                    selectSky(1);
                }
                if (areaDrawMeshes[3])
                    submitModelNode(&areaDrawNodes[3], 0);
                if (eventCut < 9 && areaDrawMeshes[1])
                    submitModelNode(&areaDrawNodes[1], 0);
            }
        } else {
            if (!(missionFlags & 0x200)) {
                missionFlags |= 0x200;
                setEnvironment(152);
                selectSky(1);
            }
            if (areaDrawMeshes[3])
                submitModelNode(&areaDrawNodes[3], 0);
            if (areaDrawMeshes[1])
                submitModelNode(&areaDrawNodes[1], 0);
        }
        return;
    }
    setEnvironment(151);
    flames[1].count = 0;
    currentArea = stageArea(focus, 0);
    if (stageLayout == 1) {
        if (!(stageEventFlags & 0x400)) {
            if (currentArea == 1 && !testPlayerBox(&stage26Exit, 0)) {
                if (!(stageEventFlags & 0x400)) {
                    stageEventFlags |= 0x400;
                    recordMissionTime(playerActors[0]->playerIndex);
                    setPlayerControlLock(1);
                    startFade((gameFlags & Timing50Hz) ? 25 : 30, ToBlack);
                }
            }
        } else if (!(stageEventFlags & 0x800) && fadeComplete()) {
            flags = progress.flags[3];
            flags |= 2;
            progress.flags[3] = flags;
            stageEventFlags |= 0x800;
            requestActorAction(playerActors[0], 2);
        }
    }
    if (areaDrawMeshes[0])
        submitModelNode(&areaDrawNodes[0], 0);
}
