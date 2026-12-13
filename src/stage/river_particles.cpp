#include "river_task.h"
#include "stage26_river.h"

void createFallSmoke()
{
    FallSmoke *current = (FallSmoke *)createTask(updateFallSmoke, 23000, sizeof(FallSmoke), "St26FallSmoke");
    int i;
    current->alternate = drawFallSmoke;
    current->group = 17;
    current->frame = 0;
    for (i = 0; i < 32; ++i)
        current->life[i] = 0;
    current->delay = 0;
    for (i = 0; i < 48; ++i)
        current->foamLife[i] = 0;
    current->foamDelay = 0;
}

void updateFallSmoke(void *data)
{
    FallSmoke *current = (FallSmoke *)data;
    int i;
    ++current->frame;
    if (current->frame > 3)
        current->frame = 0;
    ++current->delay;
    if (current->delay > 6) {
        current->delay = 0;
        for (i = 0; i < 32; ++i) {
            if (!current->life[i]) {
                current->life[i] = 240;
                current->tile[i] = (signed char)randomBelow(4);
                current->position[i].x = randomBelow(700) + 8300.0f;
                current->position[i].y = 180;
                current->position[i].z = randomBelow(100) + -7300.0f;
                current->position[i].w = 1;
                break;
            }
        }
    }
    for (i = 0; i < 32; ++i) {
        if (current->life[i]) {
            --current->life[i];
            current->position[i].y -= 0.3f;
        }
    }
    ++current->foamDelay;
    if (current->foamDelay > 0) {
        current->foamDelay = 0;
        for (i = 0; i < 48; ++i) {
            if (!current->foamLife[i]) {
                current->foamLife[i] = 30;
                current->size[i] = randomBelow(50) * 1.0f + 50;
                current->foam[i].x = randomBelow(500) + 8300.0f;
                current->foam[i].y = -70;
                current->foam[i].z = randomBelow(300) + -7600.0f;
                current->foam[i].w = 1;
                break;
            }
        }
    }
    for (i = 0; i < 48; ++i) {
        if (current->foamLife[i]) {
            --current->foamLife[i];
            current->size[i] += 250.0f / 30;
            current->foam[i].y += 8;
            current->foam[i].z += 8;
        }
    }
    drawFallSmoke(data);
}

RIVER_DRAW(FallSmoke)

void createRiverSplash(const Vec4 *position)
{
    RiverSplash *current = (RiverSplash *)createTask(updateRiverSplash, 23000, sizeof(RiverSplash), "St26WaterSplash");
    int i;
    current->alternate = drawRiverSplash;
    current->group = 17;
    copyVector(&current->origin, position);
    current->delay = 0;
    for (i = 0; i < 8; ++i)
        current->life[i] = 0;
    current->ringDelay = 0;
    for (i = 0; i < 4; ++i)
        current->ringLife[i] = 0;
}

void updateRiverSplash(void *data)
{
    RiverSplash *current = (RiverSplash *)data;
    int i;
    ++current->delay;
    if (current->delay > 4) {
        current->delay = 0;
        for (i = 0; i < 8; ++i) {
            if (!current->life[i]) {
                current->life[i] = 20;
                copyVector(&current->position[i], &current->origin);
                current->position[i].x += randomBelow(40) + -20.0f;
                current->position[i].z += randomBelow(40) + -20.0f;
                current->velocity[i].x = 0;
                current->velocity[i].y = -randomBelow(5) * 0.1f;
                current->velocity[i].z = randomBelow(30) * 0.1f;
                current->velocity[i].w = 1;
                break;
            }
        }
    }
    for (i = 0; i < 8; ++i) {
        if (current->life[i]) {
            --current->life[i];
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
        }
    }
    ++current->ringDelay;
    if (current->ringDelay > 4) {
        current->ringDelay = 0;
        for (i = 0; i < 4; ++i) {
            if (!current->ringLife[i]) {
                current->ringLife[i] = 20;
                copyVector(&current->surface[i], &current->origin);
                current->surface[i].x += randomBelow(40) + -20.0f;
                current->surface[i].z += randomBelow(40) + -20.0f;
                current->drift[i] = randomBelow(30) * 0.1f;
                break;
            }
        }
    }
    for (i = 0; i < 4; ++i) {
        if (current->ringLife[i]) {
            --current->ringLife[i];
            current->surface[i].z += current->drift[i];
        }
    }
    drawRiverSplash(data);
}

RIVER_DRAW(RiverSplash)
