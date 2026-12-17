#include "stage_traps.h"
#include "body_list.h"
#include "linkage.h"

DATA_SECTION Vec4 magmaPaths[6] = {
    {1900, -291, -3436, 1}, {1140, -291, -3450, 1},
    {1500, -5, -3957, 1}, {1500, -5, -4800, 1},
    {1267, -291, -3322, 1}, {1245, -291, -2500, 1}
};
DATA_SECTION Vec4 magmaBounds[2] = {{750, -1400, -4800, 1}, {3150, 0, -1100, 1}};

MagmaTrap *createMagmaTrap(Vec4 *paths, short count, float radius, Vec4 *bounds)
{
    MagmaTrap *trap = (MagmaTrap *)createTask(updateMagmaTrap, 9150, sizeof(MagmaTrap), "MAGMA");
    if (trap) {
        trap->delay = 0;
        trap->phase = 0;
        trap->paths = paths;
        trap->bounds = bounds;
        trap->segmentRadius = radius;
        trap->count = count;
        trap->path = 0;
        trap->registered = 0;
        trap->remaining = 0;
        zeroVector(&trap->position);
        zeroVector(&trap->rotation);
    }
    return trap;
}

void updateMagmaTrap(void *data)
{
    MagmaTrap *hazard = (MagmaTrap *)data;
    Actor *player;
    Vec4 *low, *maximum;
    if (stageSignals & EndStage) {
        if (hazard->registered)
            unregisterActor(hazard);
        destroyTask((Task *)data);
        return;
    }
    player = playerActors[0];
    if (!player)
        return;
    low = hazard->bounds;
    maximum = hazard->bounds + 1;
    if (!(player->stagePosition.x > low->x && maximum->x > player->stagePosition.x &&
          player->stagePosition.y > low->y && maximum->y > player->stagePosition.y &&
          player->stagePosition.z > low->z && maximum->z > player->stagePosition.z)) {
        if (hazard->registered) {
            unregisterActor(hazard);
            hazard->registered = 0;
        }
        return;
    }
    switch (hazard->phase) {
    case 0:
        initBody(hazard, &hazard->position, &hazard->rotation, 150, 150, 13006);
        hazard->bodyType = 0;
        hazard->shape = 3;
        hazard->damageFlags = 0xc00000;
        hazard->collisionFlags |= 1;
        hazard->damage = 10;
        ++hazard->phase;
        break;
    case 1:
        if (!hazard->registered) {
            registerActor(hazard);
            hazard->registered = 1;
        }
        ++hazard->phase;
    case 2:
        hazard->shape = 3;
        assignActorSerial(hazard);
        ++hazard->path;
        if (hazard->path >= hazard->count)
            hazard->path = 0;
        copyVector(&hazard->position, &hazard->paths[hazard->path * 2]);
        copyVector(&hazard->segmentEnd, &hazard->paths[hazard->path * 2 + 1]);
        subtractVector(&hazard->segmentStart, &hazard->segmentEnd, &hazard->position);
        hazard->remaining = squareRoot(hazard->segmentStart.x * hazard->segmentStart.x +
                                       hazard->segmentStart.z * hazard->segmentStart.z);
        normalizeXYZ(&hazard->segmentStart);
        scaleXYZInPlace(&hazard->segmentStart, hazard->radius * 2);
        hazard->position.y -= hazard->radius;
        hazard->remaining /= hazard->radius * 2;
        ++hazard->phase;
        break;
    case 3:
        addVectorInPlace(&hazard->position, &hazard->segmentStart);
        hazard->remaining -= 1;
        if (0 > hazard->remaining) {
            if (hazard->registered) {
                unregisterActor(hazard);
                hazard->registered = 0;
            }
            hazard->shape = 0;
            hazard->delay = 60;
            ++hazard->phase;
        }
        break;
    case 4:
        if (--hazard->delay < 0)
            hazard->phase = 1;
    }
}
