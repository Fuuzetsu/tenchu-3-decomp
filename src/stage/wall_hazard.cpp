#include "stage_hazards.h"
#include "body_list.h"
#include "linkage.h"

DATA_SECTION HazardStrip stage3WallsZ[2] = {
    {4300, 5200, -1700, -1040, -7200, -500, -6900, -900, -1500, -1380, 4550, 130},
    {10000, 10400, -1700, -1050, -7200, -500, -6900, -900, -1500, -1390, 10300, 70}
};

DATA_SECTION HazardStrip stage3WallsX[3] = {
    {4200, 10300, -1600, -1040, -7000, -6400, 4550, 10200, -1500, -1380, -7000, 140},
    {4200, 10600, -1600, -1050, -1450, -850, 4550, 10300, -1500, -1390, -1150, 120},
    {4200, 7800, -2000, -1100, -7400, -7010, 4550, 7800, -1800, -1750, -7100, 120}
};

DATA_SECTION Vec4 stage3Posts[2] = {
    {7400, -1300, -6600, 1}, {7400, -1300, -6840, 1}
};

void updateWallHazard(void *data)
{
    WallHazard *trap = (WallHazard *)data;
    Actor *hero = playerActors[0];
    HazardStrip *region;
    int j;
    if (stageSignals & EndStage) {
        unregisterActor(trap);
        destroyTask((Task *)data);
        return;
    }
    trap->shape = 0;
    for (j = 0; j < trap->count; ++j) {
        region = &trap->strips[j];
        if (hero->stagePosition.x > region->minX && region->maxX > hero->stagePosition.x &&
            hero->stagePosition.y > region->minY && region->maxY > hero->stagePosition.y &&
            hero->stagePosition.z > region->minZ && region->maxZ > hero->stagePosition.z) {
            if (!trap->alongZ) {
                trap->position.x = hero->stagePosition.x;
                if (region->start > trap->position.x)
                    trap->position.x = region->start;
                else if (trap->position.x > region->end)
                    trap->position.x = region->end;
                trap->position.z = region->fixedAxis;
            } else {
                trap->position.x = region->fixedAxis;
                trap->position.z = hero->stagePosition.z;
                if (region->start > trap->position.z)
                    trap->position.z = region->start;
                else if (trap->position.z > region->end)
                    trap->position.z = region->end;
            }
            trap->position.y = region->bottom;
            trap->height = region->top - region->bottom;
            trap->radius = region->radius;
            trap->shape = 2;
            break;
        }
    }
}

void releaseHazard(void *data)
{
    CollisionBody *hazard = (CollisionBody *)data;
    if (stageSignals & EndStage) {
        unregisterActor(hazard);
        destroyTask((Task *)data);
    }
}

WallHazard *createWallHazard(HazardStrip *strips, short count, signed char alongZ)
{
    WallHazard *trap = (WallHazard *)createTask(updateWallHazard, 9150, sizeof(WallHazard), "SINOBI");
    if (trap) {
        initBody(trap, &trap->position, &trap->rotation, 60, -30, 13010);
        trap->bodyType = 0;
        trap->shape = 0;
        trap->damageFlags = 2;
        trap->collisionFlags |= 1;
        trap->flags9a = 1;
        trap->damage = 2;
        registerActor(trap);
        trap->unknownA9 = 1;
        trap->strips = strips;
        trap->count = count;
        trap->alongZ = alongZ;
        trap->unknownA4 = 0;
        trap->alternate = releaseHazard;
    }
    return trap;
}

void updateFixedHazard(void *data)
{
    FixedHazard *trap = (FixedHazard *)data;
    if (stageSignals & EndStage) {
        unregisterActor(trap);
        destroyTask((Task *)data);
        return;
    }
    if (areaIsActive(&trap->position, 0))
        trap->shape = 2;
    else
        trap->shape = 0;
}

FixedHazard *createFixedHazard(Vec4 *position, float radius, float height)
{
    FixedHazard *trap = (FixedHazard *)createTask(updateFixedHazard, 9150, sizeof(FixedHazard), "SINOBI");
    if (trap) {
        initBody(trap, position, &trap->rotation, radius, height, 13010);
        trap->bodyType = 0;
        trap->shape = 0;
        trap->damageFlags = 2;
        trap->collisionFlags |= 1;
        trap->damage = 2;
        registerActor(trap);
        trap->unknownA5 = 1;
        trap->unknownA0 = 0;
        trap->alternate = releaseHazard;
    }
    return trap;
}

void startStage3Hazards()
{
    createWallHazard(stage3WallsZ, 2, 1);
    createWallHazard(stage3WallsX, 3, 0);
    createFixedHazard(&stage3Posts[0], 200, -400);
    createFixedHazard(&stage3Posts[1], 200, -400);
}
