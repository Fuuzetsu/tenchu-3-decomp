#include "area_update.h"
#include "camera_control.h"
#include "camera_data.h"
#include "fixed_flames.h"
#include "light_patch.h"
#include "linkage.h"
#include "mission_event.h"
#include "player_camera.h"
#include "screen.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);

struct BindingShift {
    int count;
    int bytes[8];
};

struct RaisedAreas {
    int count;
    RaisedArea *boxes;
};

DATA_SECTION BindingShift stage3BindingShifts[] = {
    {4, {0, 0x115800, 0x1a6000, 0x141800}},
    {3, {0, 0x115800, 0x2f4800}},
    {3, {0, 0x115800, 0x2f4800}}
};
DATA_SECTION RaisedAreas stage3ViewRegions = {3, stage3RaisedAreas};
DATA_SECTION Vec4 stage3Arrivals[] = {
    {16145.557f, -470, -5215.538f, 3.1415927f},
    {17232.479f, -450, -2228.5767f, 1.5707964f},
    {17130, -240, -4473.935f, 1.5707964f},
    {15578, -1010.1f, -4800, 1.5707964f},
    {8800.576f, -1073, -4957.88f, 0},
    {10075, -1048, -1883.7979f, 4.712389f},
    {9934.232f, -842, -4051, 4.712389f},
    {8462, -1287.1f, -4828, 0},
    {5223, -926, -4193, 4.712389f},
    {4447, -440, -10167, 4.712389f}
};

DATA_SECTION unsigned stage3DrawMasks[] = {
    ~0u, 2, 2, 2, 6, 6, 12, 4, 4, 14, 10, 10, 14, 6,
    6, 6, 14, 12, 8, 8, 55, 55, 59, 55, 63, 62, 62, 62
};
DATA_SECTION unsigned stage3RikimaruMasks[] = {0x23, 14, 10, 10};
DATA_SECTION unsigned stage3AyameMasks[] = {9, 10, 14};
DATA_SECTION unsigned stage3TesshuMasks[] = {2, 10};
DATA_SECTION unsigned stage3AreaMasks[] = {
    ~0u, 0x8000006, 0x800001e, 0x800000c, 0x80000f4, 0xf0, 0xae0,
    0xc0001a0, 0xc000180, 0xa40, 0x80400, 0x1a00, 0x17800, 0x13000,
    0x1d000, 0x1c000, 0x7d000, 0xf0000, 0xe0000, 0xe0400, 0x6300000,
    0x4b00000, 0x9c00000, 0x8e00000, 0x9400000, 0x6100000, 0x6300000, 0x9c00000
};

void shiftAreaBindings(const BindingShift *change)
{
    int i;
    for (i = 0; i < 8; ++i)
        loadedAreas[i] = EmptyArea;
    // Forward order propagates the first table to every following slot.
    for (i = 1; i < change->count; ++i)
        memcpy(areaSlots[i].bindings, areaSlots[i - 1].bindings, sizeof(areaBindingBuffers[i]));
}

signed char checkStage3Transition()
{
    switch ((int)currentArea) {
    case 40:
        if (mission->player->position.y < -1100)
            break;
        if (actorFacing(playerActors[0]) == 2)
            return beginAreaTransition(30, 0, 0x10);
        break;
    case 41:
        if (mission->player->position.y < -1050)
            break;
        if (actorFacing(playerActors[0]) == 1)
            return beginAreaTransition(30, 0, 0x20);
        break;
    case 42:
        if (!(playerActors[0]->stateFlags & 0x20000000))
            break;
        return beginAreaTransition(30, 0, 0x40);
    case 43:
        if (!(playerActors[0]->stateFlags & 0x20000000))
            break;
        return beginAreaTransition(30, 0, 0x80);
    case 44:
        if (mission->player->position.y < -500)
            break;
        if (!actorFacing(playerActors[0]))
            return beginAreaTransition(30, 1, 0x100);
        break;
    case 45:
        if (mission->player->position.y < -500)
            break;
        if (actorFacing(playerActors[0]) == 3)
            return beginAreaTransition(30, 1, 0x200);
        break;
    case 46:
        return beginAreaTransition(30, 1, 0x400);
    case 47:
        return beginAreaTransition(30, 1, 0x800);
    case 38:
        if (!(playerActors[0]->stateFlags & 0x20000000))
            break;
        return beginAreaTransition(30, 1, 0x1000);
    case 39:
        if (!(playerActors[0]->stateFlags & 0x20000000))
            break;
        return beginAreaTransition(30, 2, 0x2000);
    }
    return 0;
}

void relocateStage3Player()
{
    int arrival = -1;
    switch (stageEventFlags & ~15) {
    case 0x10: arrival = 0; break;
    case 0x20: arrival = 1; break;
    case 0x40: arrival = 2; break;
    case 0x80: arrival = 3; break;
    case 0x100: arrival = 4; break;
    case 0x200: arrival = 5; break;
    case 0x400: arrival = 6; break;
    case 0x800: arrival = 7; break;
    case 0x1000: arrival = 8; break;
    case 0x2000: arrival = 9; break;
    }
    if (arrival != -1) {
        mission->player->cameraMode = RebaseCamera;
        copyVector(&mission->player->stagePosition, &stage3Arrivals[arrival]);
        mission->player->stagePosition.w = 1.0f;
        mission->player->lighting.rotation.y = wrapAngle(stage3Arrivals[arrival].w);
        copyVector(&mission->player->previousPosition, &mission->player->stagePosition);
        copyVector(&mission->player->lighting.position, &mission->player->stagePosition);
        copyVector(&mission->player->position, &mission->player->stagePosition);
        switch (arrival) {
        case 0: case 1: case 4: case 5:
            resetCameraController(cameraControllers[0], &playerActors[0]->stagePosition,
                                  playerActors[0]->lighting.rotation.y, 0);
        }
        if (arrival == 1) {
            setActorAction(mission->player, 0);
            playActorAnimation(mission->player, 0, 0);
        }
    }
    startFade((gameFlags & Timing50Hz) ? 25 : 30, FromBlack);
    stageEventFlags &= 15;
    missionFlags = ReplaceStageAreas | AreaFadePending;
}

void selectStage3View(signed char room)
{
    if (room <= 19) {
        stageView = 1;
        cameraZone = 0;
        return;
    }
    switch ((int)room) {
    case 21:
        cameraZone = 0;
        if (mission->player->position.y > -1000)
            stageView = 1;
        else
            stageView = 0;
        break;
    case 23:
        cameraZone = 0;
        stageView = 1;
        break;
    case 24:
        if (mission->player->position.y >= stage3ViewRegions.boxes[0].minY) {
            // On this level a miss leaves the previous zone active.
            for (room = 0; room < stage3ViewRegions.count; ++room) {
                if (stage3ViewRegions.boxes[room].minX <= mission->player->position.x &&
                    mission->player->position.x <= stage3ViewRegions.boxes[room].maxX &&
                    stage3ViewRegions.boxes[room].maxZ >= mission->player->position.z &&
                    mission->player->position.z >= stage3ViewRegions.boxes[room].minZ) {
                    cameraZone = room;
                    stageView = 1;
                }
            }
        } else {
            cameraZone = 0;
            stageView = 0;
        }
        break;
    case 25:
        cameraZone = 0;
        if (mission->player->position.y > -880)
            stageView = 1;
        else
            stageView = 0;
        break;
    default:
        stageView = 0;
        cameraZone = 0;
    }
}

// Mode 3 uses a different pass during events.
#define DRAW_STAGE3(pass) \
    for (i = 0; i < 6; ++i) { \
        if ((loadedAreas[i] & AreaReady) && ((1 << i) & drawMask)) { \
            if (!areaDrawModes[i]) { \
                if (areaDrawMeshes[i]) \
                    submitModelNode(&areaDrawNodes[i], 0); \
            } else if (areaDrawModes[i] == 3) { \
                if (areaDrawMeshes[i]) \
                    submitModelNode(&areaDrawNodes[i], pass); \
            } else { \
                if (areaDrawMeshes[i]) \
                    submitModelNode(&areaDrawNodes[i], 0x7000); \
            } \
        } \
    }

void updateStage3Area(Vec4 *focus)
{
    signed char lightSet;
    int i;
    unsigned drawMask;
    resetAreaDraws();
    stageViewMode = 0;
    buildViewBoxes(5000.0f, 5);
    if (missionFlags & 1) {
        activeAreaMask = 0;
        if (!stageLayout) {
            if (stageEventIndex != 1)
                activeAreaMask = 0x400;
            drawMask = stage3RikimaruMasks[stageEventIndex];
        } else if (stageLayout == 1) {
            if (stageEventIndex != 2)
                activeAreaMask = 0x400;
            drawMask = stage3AyameMasks[stageEventIndex];
        } else {
            if (stageEventIndex)
                activeAreaMask = 0x400;
            drawMask = stage3TesshuMasks[stageEventIndex];
        }
        DRAW_STAGE3(1)
        updateStage3Flames();
        return;
    }
    if ((missionFlags & ReplaceStageAreas) || (missionFlags & ReplaceStageHeights)) {
        if (missionFlags & AreaFadePending) {
            finishAreaTransition();
        } else if (areaFadeFrames) {
            --areaFadeFrames;
        } else {
            if (!(missionFlags & ReplaceStageHeights)) {
                shiftAreaBindings(&stage3BindingShifts[areaChangeIndex]);
                missionFlags |= ReplaceStageHeights;
            } else {
                if (replaceStageAreas(&stage3AreaChanges[areaChangeIndex]))
                    relocateStage3Player();
            }
            return;
        }
    }
    if (focus->x < 10500.0f) {
        currentArea = stageArea(focus, 0);
        lightSet = stageArea(focus, 2);
    } else {
        currentArea = stageArea(focus, 1);
        if (!stageLayout) {
            if (currentArea == 82 && stageEventIndex == 1)
                currentArea = 51;
        } else if (stageLayout == 1) {
            if (currentArea == 82 && stageEventIndex == 2)
                currentArea = 51;
        }
        lightSet = stageArea(focus, 3);
    }
    selectStage3View(lightSet);
    activeAreaMask = stage3AreaMasks[lightSet];
    if (!checkStage3Transition()) {
        checkAreaTransition(currentArea);
        requestArea(currentArea - 1);
    }
    areaLights.count = 0;
    for (i = 0; i < stage3LightSets[lightSet].count; ++i)
        selectAreaLights(&areaLights, focus, &stage3LightGroups[stage3LightSets[lightSet].groups[i]]);
    applyAreaLights();
    if (gameplaySuspended()) {
        drawMask = 0x1b;
        activeAreaMask = 0x6300000;
    } else {
        drawMask = stage3DrawMasks[lightSet];
        if (lightSet == 16) {
            if (focus->y <= -1100)
                drawMask &= ~2;
        } else if (lightSet == 24) {
            if (focus->y >= -1470)
                drawMask &= ~1;
        }
    }
    updateStage3Flames();
    DRAW_STAGE3(0x7001)
}
#undef DRAW_STAGE3
