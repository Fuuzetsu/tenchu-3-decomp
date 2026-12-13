#include "foliage.h"
#include "linkage.h"
#include "stage.h"
#include "view.h"

DATA_SECTION MapleRegion mapleRegions[6] = {
    {2758, 3230, -3340, -2165, -7210, -5291},
    {3230, 4494, -3340, -2165, -7210, -6359},
    {7204, 8925, -3018, -1377, -9831, -8273},
    {6571, 8937, -2858, -2490, -11676, -10490},
    {10006, 12896, -3625, -2948, -11602, -9722},
    {4800, 6166, -6008, -4536, -4663, -530}
};

int inMapleRegion(const Vec4 *position)
{
    int i;
    for (i = 0; i < 6; ++i) {
        if (position->x >= mapleRegions[i].minX && position->x <= mapleRegions[i].maxX &&
            position->y >= mapleRegions[i].minY && position->y <= mapleRegions[i].maxY &&
            position->z >= mapleRegions[i].minZ && position->z <= mapleRegions[i].maxZ)
            return 1;
    }
    return 0;
}

MapleLeaves *startMapleLeaves()
{
    MapleLeaves *current = (MapleLeaves *)createTask(updateMapleLeaves, 23000, sizeof(MapleLeaves), "Maple");
    int i;
    current->alternate = drawMapleLeaves;
    current->group = 17;
    zeroVector(&current->center);
    current->spin.w = 0;
    for (i = 0; i < 20; ++i) {
        zeroVector(&current->rotation[i]);
        current->phase[i] = 0;
    }
    return current;
}

void updateMapleLeaves(void *data)
{
    MapleLeaves *current = (MapleLeaves *)data;
    int i;
    Vec4 offset;
    float radius;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&offset, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&offset, &offset);
    scaleXYZ(&offset, &offset, 200);
    addVector(&current->center, &primaryCamera->eye, &offset);
    for (i = 0; i < 20; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->center);
            current->position[i].x += (randomUnit() + -0.5f) * 800;
            current->position[i].z += (randomUnit() + -0.5f) * 800;
            current->position[i].y -= randomUnit() * 300;
            current->tile[i] = (short)randomBelow(4);
            current->alpha[i] = 0;
            ++current->phase[i];
            // Fall through and move the new leaf on the same tick.
        case 1:
            radius = distanceXYZ(&current->center, &current->position[i]);
            offset.x = randomUnit() + -0.5f;
            offset.y = randomUnit();
            offset.z = randomUnit() + -0.5f;
            offset.w = 0;
            addVector(&current->position[i], &current->position[i], &offset);
            if (stageWind)
                addVector(&current->position[i], &current->position[i], &stageWind->velocity);
            current->spin.x = (randomUnit() + -0.5f) * 0.5f;
            current->spin.y = (randomUnit() + -0.5f) * 0.5f;
            current->spin.z = (randomUnit() + -0.5f) * 0.5f;
            current->rotation[i].x = wrapAngle(current->rotation[i].x + current->spin.x);
            current->rotation[i].y = wrapAngle(current->rotation[i].y + current->spin.y);
            current->rotation[i].z = wrapAngle(current->rotation[i].z + current->spin.z);
            if (radius < 700) {
                if (current->alpha[i] < 240)
                    current->alpha[i] += 20;
            } else {
                if (current->alpha[i] >= 10)
                    current->alpha[i] -= 10;
                else
                    current->phase[i] = 0;
            }
        }
    }
    drawMapleLeaves(data);
}

void drawMapleLeaves(void *data)
{
    MapleLeaves *current = (MapleLeaves *)data;
    renderMapleLeaves(current);
}
