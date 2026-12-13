#include "area_lights.h"
#include "camera_control.h"
#include "camera_data.h"
#include "continue.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "player_camera.h"
#include "screen.h"
#include "stage.h"
#include "stage30.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_transition.h"

// Stage 29 checks the openings before the regions on either side.
// Some overlap in X and Z and are distinguished by height alone.
signed char stage29AreaAt(const Vec4 *p, signed char map)
{
    if (p->x > 2750 && p->x < 3250 && p->y > -1500 && p->z < -6000 && p->z > -6350)
        return 46;
    if (p->x > 1790 && p->x < 2060 && p->y > -1500 && p->z < -4850 && p->z > -5200)
        return 47;
    if (p->x > 1300 && p->x < 1540 && p->y > -1500 && p->z < -5600 && p->z > -5870)
        return 49;
    if (p->x > 7800 && p->x < 7935 && p->y > -700 && p->z < -2390 && p->z > -2600)
        return 40;
    if (p->x > 3730 && p->x < 3880 && p->y > -700 && p->z < -5000 && p->z > -5100)
        return 41;
    if (p->x > 8600 && p->x < 8750 && p->y > -1200 && p->z < -1000 && p->z > -1200)
        return 42;
    if (p->x > 2200 && p->x < 2300 && p->y > -1200 && p->z < -4200 && p->z > -4400)
        return 43;
    if ((!stageLayout && stageEventIndex > 0) || stageLayout == 1) {
        if (p->x > 2000 && p->x < 2200 && p->y > -1500 && p->z < -4540 && p->z > -4760)
            return 60;
    }
    if (p->x > 1830 && p->x < 2055 && p->y > -1500 && p->z < -4900 && p->z > -5150)
        return 61;
    if (p->x > 7933 && p->x < 8320 && p->z < -2390 && p->z > -2600)
        return 15;
    if (p->x > 3730 && p->x < 3880 && p->z < -5099 && p->z > -5450)
        return 16;
    if (p->x > 8600 && p->x < 8750 && p->z < -750 && p->z > -1200)
        return 17;
    if (p->x > 2165 && p->x < 2329 && p->z < -3890 && p->z > -4300)
        return 18;
    if (p->x > 6100 && p->x < 6250 && p->z < -2900 && p->z > -3200)
        return 44;
    if (p->x > 5900 && p->x < 6100 && p->z < -2900 && p->z > -3200)
        return 45;
    if (p->x > 4500 && p->x < 7650)
        return 48;
    if (p->x > 1200 && p->x < 3600 && p->y > -1800 && p->z < -3600 && p->z > -6500)
        return 48;
    if (p->y < -1000)
        return 48;
    return 0;
}

signed char stage30AreaAt(const Vec4 *p, signed char map)
{
    if (p->x > 2400 && p->x < 3500 && p->y > -1900 && p->z < -1360 && p->z > -2930)
        return 46;
    return 0;
}

void selectStage29View(signed char area)
{
    switch (area) {
    case 0:
        stageView = 0;
        cameraZone = 0;
        break;
    default:
        stageView = 1;
        cameraZone = 0;
    }
}

DATA_SECTION Vec4 stage29Arrivals[6] = {
    {3798, -600, -5138, 0}, {7951, -499, -2495, 4.712389f},
    {2259, -1100, -4180, 3.1415927f}, {8680, -1099, -986, 3.1415927f},
    {5631, -1200, -3062, 1.5707964f}, {6373, -1200, -3090, 4.712389f}
};

void relocateStage29Player()
{
    int arrival = -1;
    switch (stageEventFlags & ~15) {
    case 0x10: arrival = 0; break;
    case 0x20: arrival = 1; break;
    case 0x40: arrival = 2; break;
    case 0x80: arrival = 3; break;
    case 0x100: arrival = 4; break;
    case 0x200: arrival = 5; break;
    }
    if (arrival != -1) {
        mission->player->cameraMode = RebaseCamera;
        copyVector(&mission->player->stagePosition, &stage29Arrivals[arrival]);
        mission->player->stagePosition.w = 1.0f;
        mission->player->lighting.rotation.y = wrapAngle(stage29Arrivals[arrival].w);
        copyVector(&mission->player->previousPosition, &mission->player->stagePosition);
        copyVector(&mission->player->lighting.position, &mission->player->stagePosition);
        copyVector(&mission->player->position, &mission->player->stagePosition);
        switch (arrival) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            resetCameraController(cameraControllers[0], &playerActors[0]->stagePosition,
                                  playerActors[0]->lighting.rotation.y, 0);
        }
    }
    startFade((gameFlags & Timing50Hz) ? 25 : 29, FromBlack);
    stageEventFlags &= 15;
    missionFlags = ReplaceStageAreas | AreaFadePending;
}

int beginGatedAreaTransition(int frames, unsigned short index, unsigned short flags)
{
    if (eventEligibility(playerActors[0]) != 1)
        return 0;
    if (actorBusy(playerActors[0]))
        return 0;
    if (missionFlags & 2)
        return 0;
    if (!(missionFlags & ReplaceStageAreas)) {
        startFade(frames, ToBlack);
        missionFlags |= ReplaceStageAreas;
        areaFadeFrames = (unsigned short)frames;
        stageEventFlags |= flags;
        areaChangeIndex = index;
        setPlayerControlLock(1);
        timerFlags |= 1;
        gameFlags |= 0x1000000;
        return 1;
    }
    return 0;
}

signed char checkStage29Transition()
{
    switch ((int)currentArea) {
    case 40: return beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 1, 0x10);
    case 41: return beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 0, 0x20);
    case 42: return beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 1, 0x40);
    case 43: return beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 0, 0x80);
    case 44: return beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 1, 0x100);
    case 45: return beginGatedAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, 0, 0x200);
    }
    return 0;
}

void updateStage29Area(Vec4 *focus)
{
    signed char room;
    int index, drawIndex;
    (void)drawIndex;
    resetAreaDraws();
    stageViewMode = 0;
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        submitModelNode(&areaDrawNodes[0], 0);
        updateStage29Flames();
        return;
    }
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (!(missionFlags & ReplaceStageHeights)) {
                if (replaceStageAreas(&stage29AreaChanges[areaChangeIndex])) {
                    missionFlags |= ReplaceStageHeights;
                    missionFlags &= ~AreaFadePending;
                }
            } else {
                relocateStage29Player();
                missionFlags &= ~ReplaceStageHeights;
                missionFlags |= AreaFadePending;
            }
            return;
        }
    }
    if (focus->x > 6000.0f)
        room = 0;
    else
        room = 1;
    currentArea = stage29AreaAt(focus, 0);
    checkStage29Transition();
    selectStage29View(currentArea);
    activeAreaMask = room;
    areaLights.count = 0;
    for (index = 0; index < stage29LightSets[room].count; ++index)
        selectAreaLights(&areaLights, focus, &stage29LightGroups[stage29LightSets[room].groups[index]]);
    applyAreaLights();
    updateStage29Flames();
    submitModelNode(&areaDrawNodes[0], 0);
}

void updateStage30Area(Vec4 *focus)
{
    int drawIndex = -1;
    signed char region = -1;
    int k, lightSet;
    resetAreaDraws();
    stageViewMode = 0;
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        submitModelNode(&areaDrawNodes[0], 0);
        updateStage30Flames();
        return;
    }
    // Keep the register order of the other stages. There is no replacement work here.
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
    }
    currentArea = stage30AreaAt(focus, 0);
    selectStage30View(currentArea);
    areaLights.count = 0;
    lightSet = 2;
    for (k = 0; k < stage30LightSets[lightSet].count; ++k)
        selectAreaLights(&areaLights, focus, &stage30LightGroups[stage30LightSets[lightSet].groups[k]]);
    applyAreaLights();
    updateStage30Flames();
    submitModelNode(&areaDrawNodes[0], 0);
}
