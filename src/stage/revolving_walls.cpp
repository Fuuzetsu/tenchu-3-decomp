#include "audio.h"
#include "camera_control.h"
#include "continue.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_scenery.h"

struct RevolvingWall : Task {
    unsigned short releasePhase, unknown22;
    unsigned char cameraFinished, unknown25[3];
    unsigned short phase;
    unsigned char frames, unknown2B;
    unsigned short slot, unknown2E;
    float turn;
    ModelLighting model;
};

struct PassageZone {
    StageBox box;
    int camera;
};

DATA_SECTION Vec4 stage7CameraEye = {};
DATA_SECTION PassageZone passageZones[] = {
    {{1210, 1295, -1750, -1800, -1980, -2020}, 1},
    {{2105, 2190, -1750, -1800, -1680, -1720}, 3},
    {{1530, 1570, -1750, -1800, -2100, -2170}, 2},
    {{2230, 2270, -1750, -1800, -3155, -3180}, 4},
    {{2605, 2625, -1750, -1800, -3380, -3420}, 5},
    {{1630, 1645, -1250, -1450, -4030, -4070}, 6},
    {{3680, 3720, -1250, -1450, -4305, -4330}, 7},
    {{630, 670, -3750, -3900, -3650, -3665}, 8},
    {{1030, 1070, -3750, -3900, -3520, -3540}, 9},
    {{605, 625, -3750, -3900, -2980, -3020}, 10}
};
DATA_SECTION int revolvingWallFiles[] = {402, 403, 404, 405, 406, 407, 408, 410, 409, 411};
DATA_SECTION PropPlacement revolvingWalls[] = {
    {0, {1350, -1900, -2000, 0}},
    {3600, {2100, -1900, -1700, 0}},
    {8016, {1550, -1900, -2200, 0}},
    {12864, {2250, -1900, -3100, 0}},
    {17120, {2550, -1900, -3400, 0}},
    {20464, {1700, -1400, -4050, 0}},
    {25792, {3720, -1400, -4250, 0}},
    {35248, {650, -3900, -3595, 0}},
    {32224, {1050, -3900, -3595, 0}},
    {38272, {550, -3900, -3000, 0}}
};

int checkStage7Zone()
{
    signed char index = currentArea - 60;
    PassageZone *zone;
    if (index < 0 || index > 9)
        return 0;
    zone = &passageZones[index];
    if (mission->player->position.x >= zone->box.minX &&
        mission->player->position.x <= zone->box.maxX &&
        mission->player->position.z <= zone->box.maxZ &&
        mission->player->position.z >= zone->box.minZ &&
        mission->player->position.y <= zone->box.maxY &&
        mission->player->position.y >= zone->box.minY) {
        stageEffectFlags |= 1 << index;
        return 1;
    }
    return 0;
}

void drawRevolvingWall(void *task)
{
    RevolvingWall *wall = (RevolvingWall *)task;
    if (!stageActive)
        return;
    advanceModelAnimation(&wall->model);
    updateModelBounds(&wall->model);
    drawModel(&wall->model, 2);
}

void releaseRevolvingWall(void *task)
{
    RevolvingWall *wall = (RevolvingWall *)task;
    switch (wall->releasePhase) {
    case 0:
        releaseLegacyModel(&wall->model);
        ++wall->releasePhase;
        break;
    case 1:
        destroyTask(wall);
    }
}

void updateRevolvingWall(void *task)
{
    RevolvingWall *wall = (RevolvingWall *)task;
    unsigned flag = 1;
    if (stageSignals & EndStage) {
        wall->releasePhase = 0;
        wall->update = releaseRevolvingWall;
        wall->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    flag <<= wall->slot;
    switch (wall->phase) {
    case 0:
        if (!(stageEffectFlags & flag))
            break;
        ++wall->phase;
    case 1:
        // Wait for the player's passage animation to finish blending.
        if (!(stageEffectFlags & 0x80000000))
            break;
        ++wall->phase;
    case 2:
        wall->cameraFinished = 0;
        startCameraEvent(0, passageZones[wall->slot].camera, &wall->cameraFinished, &stage7CameraEye, 0);
        rotateActorAround(playerActors[0], &revolvingWalls[wall->slot].position, 0);
        wall->turn = 0.05235988f;
        wall->frames = 30;
        ++wall->phase;
        break;
    case 3:
        if (wall->frames) {
            rotateActorAround(playerActors[0], &revolvingWalls[wall->slot].position, 0);
            --wall->frames;
            break;
        }
        wall->frames = 0;
        playPositionSound(0xc73, &wall->model.position);
        ++wall->phase;
    case 4:
        rotateActorAround(playerActors[0], &revolvingWalls[wall->slot].position, wall->turn);
        wall->model.rotation.y = wrapAngle(wall->model.rotation.y + wall->turn);
        ++wall->frames;
        if (wall->frames >= 60) {
            ++wall->phase;
            playPositionSound(0xc73, &wall->model.position);
            if (inCeilingTrapArea())
                createCeilingTrap();
        }
        break;
    case 5:
        if (!wall->cameraFinished)
            rotateActorAround(playerActors[0], &revolvingWalls[wall->slot].position, 0);
        else {
            endCameraEvent(0);
            stageEffectFlags &= 0x1f9ec00;
            wall->phase = 0;
        }
    }
    advanceModelAnimation(&wall->model);
    updateModelBounds(&wall->model);
    drawModel(&wall->model, 2);
}

void createRevolvingWall(CollisionGroup *geometry)
{
    RevolvingWall *wall = (RevolvingWall *)createTask(updateRevolvingWall, 7000, sizeof(RevolvingWall), "DOND");
    if (wall) {
        wall->releasePhase = 0;
        wall->unknown22 = 0;
        wall->phase = 0;
        wall->unknown2B = 0;
        wall->frames = 0;
        wall->unknown2E = 0;
        wall->slot = geometry->index - 16;
        initLegacyItem(&wall->model, (int *)(stageObjectData + revolvingWalls[wall->slot].offset), 0,
                       revolvingWallFiles[wall->slot], 1);
        wall->model.position.x = revolvingWalls[wall->slot].position.x;
        wall->model.position.y = revolvingWalls[wall->slot].position.y;
        wall->model.position.z = revolvingWalls[wall->slot].position.z;
        wall->alternate = drawRevolvingWall;
        wall->group = 17;
    }
}

int inCeilingTrapArea()
{
    if (currentArea == 68 || currentArea == 69 || currentArea == 77)
        return 1;
    return 0;
}
