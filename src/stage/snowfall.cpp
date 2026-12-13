#include "effect_surface.h"
#include "linkage.h"
#include "snowfall.h"
#include "stage.h"
#include "view.h"
#include "wind.h"

DATA_SECTION SnowShelter snowShelters[10] = {
    {6588, 10311, -1830, -1043, -17504, -13054},
    {5296, 6277, -1830, -886, -23550, -21900},
    {6402, 8101, -1413, 0, -22636, -21514},
    {6004, 6559, -1413, 0, -22000, -20054},
    {6300, 6559, -1450, -1200, -19950, -19500},
    {6150, 6559, -1750, -300, -20250, -19950},
    {21952, 22416, -923, -599, -10273, -9972},
    {21685, 22716, -1006, -599, -10047, -9429},
    {21992, 22416, -996, -599, -9429, -9128},
    {-500, 500, -1000, 0, -500, 500}
};

int snowRegion(const Vec4 *point)
{
    for (int i = 0; i < 10; ++i) {
        if (point->x >= snowShelters[i].minX && point->x < snowShelters[i].maxX &&
            point->y >= snowShelters[i].minY && point->y < snowShelters[i].maxY &&
            point->z >= snowShelters[i].minZ && point->z < snowShelters[i].maxZ) {
            switch (i) {
            case 0: return 4;
            case 1: return 1;
            case 2: return 3;
            case 3:
            case 4:
            case 5: return 2;
            default: return 5;
            }
        }
    }
    return 0;
}

int allowSnowfall(const Vec4 *center)
{
    if (center->x >= 11200 && center->x < 14000 && center->z >= -11300 && center->z < -7000)
        return 0;
    return 1;
}

Snowfall *startSnowfall()
{
    Snowfall *current = (Snowfall *)createTask(updateSnowfall, 23000, sizeof(Snowfall), "Snows");
    int i;
    if (current) {
        current->alternate = drawSnowfall;
        current->group = 17;
        for (i = 0; i < 120; ++i)
            current->flakes.phase[i] = 0;
        for (i = 0; i < 20; ++i)
            current->mist.phase[i] = 0;
        for (i = 0; i < 70; ++i)
            current->points.phase[i] = 0;
    }
    return current;
}

void updateSnowfall(void *data)
{
    Snowfall *current = (Snowfall *)data;
    Vec4 offset;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&offset, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&offset, &offset);
    scaleXYZ(&offset, &offset, 400);
    addVector(&current->center, &primaryCamera->eye, &offset);
    if (allowSnowfall(&current->center)) {
        updateSnowflakes(current, &current->flakes);
        updateSnowPoints(current, &current->points);
    }
    updateSnowMist(current, &current->mist);
}

void drawSnowfall(void *data)
{
    Snowfall *current = (Snowfall *)data;
    if (allowSnowfall(&current->center)) {
        drawSnowflakes(current, &current->flakes);
        drawSnowPoints(current, &current->points);
    }
    drawSnowMist(current, &current->mist);
}

void updateSnowflakes(Snowfall *snow, Snowflakes *layer)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 120; ++i) {
        switch (layer->phase[i]) {
        case 0:
            copyVector(&layer->position[i], &snow->center);
            layer->position[i].x += (randomUnit() + -0.5f) * 800;
            layer->position[i].z += (randomUnit() + -0.5f) * 800;
            layer->position[i].y += (randomUnit() + -0.5f) * 800;
            layer->speed[i] = 2;
            layer->size[i] = 7;
            layer->tile[i] = (short)randomBelow(4);
            layer->alpha[i] = 0;
            layer->age[i] = 0;
            ++layer->phase[i];
            break;
        case 1:
            if (stageWind) {
                scaleXYZ(&drift, &stageWind->velocity, 1);
                addVector(&layer->position[i], &layer->position[i], &drift);
            }
            layer->position[i].y += layer->speed[i];
            layer->position[i].x += (randomUnit() + -0.5f) * 0.5f;
            layer->position[i].z += (randomUnit() + -0.5f) * 0.5f;
            if (layer->age[i] < 20)
                layer->alpha[i] = (unsigned char)layer->age[i];
            else
                layer->alpha[i] = 20;
            ++layer->age[i];
            if (distanceXYZ(&layer->position[i], &snow->center) > 500)
                layer->phase[i] = 0;
        }
    }
    drawSnowflakes(snow, layer);
}

void updateSnowMist(Snowfall *snow, SnowMist *layer)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 20; ++i) {
        switch (layer->phase[i]) {
        case 0:
            copyVector(&layer->position[i], &snow->center);
            layer->position[i].x += (randomUnit() + -0.5f) * 640;
            layer->position[i].z += (randomUnit() + -0.5f) * 640;
            layer->position[i].y += findEffectGround(&layer->position[i].y, layer->position[i].x,
                                                     layer->position[i].y, layer->position[i].z);
            layer->velocity[i].x = (randomUnit() + -0.5f) * 0.4f;
            layer->velocity[i].y = -0.3f;
            layer->velocity[i].z = (randomUnit() + -0.5f) * 0.4f;
            layer->velocity[i].w = 0;
            layer->size[i] = randomUnit() * 50 + 100;
            layer->alpha[i] = 0;
            layer->age[i] = 0;
            ++layer->phase[i];
            break;
        case 1:
            if (stageWind) {
                scaleXYZ(&drift, &stageWind->velocity, 8);
                addVector(&layer->position[i], &layer->position[i], &drift);
            }
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            layer->size[i] += 1;
            if (layer->age[i] < 20)
                layer->alpha[i] = (unsigned char)layer->age[i];
            else
                layer->alpha[i] = (unsigned char)(40 - layer->age[i]);
            ++layer->age[i];
            if (layer->age[i] >= 40)
                layer->phase[i] = 0;
            if (distanceXYZ(&layer->position[i], &snow->center) > 400)
                layer->phase[i] = 0;
        }
    }
    drawSnowMist(snow, layer);
}

void updateSnowPoints(Snowfall *snow, SnowPoints *layer)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 70; ++i) {
        switch (layer->phase[i]) {
        case 0:
            copyVector(&layer->position[i], &snow->center);
            layer->position[i].x += (randomUnit() + -0.5f) * 640;
            layer->position[i].z += (randomUnit() + -0.5f) * 640;
            layer->position[i].y += findEffectGround(&layer->position[i].y, layer->position[i].x,
                                                     layer->position[i].y, layer->position[i].z);
            layer->velocity[i].x = (randomUnit() + -0.5f) * 0.4f;
            layer->velocity[i].y = (randomUnit() + -2.0f) * 1;
            layer->velocity[i].z = (randomUnit() + -0.5f) * 0.4f;
            layer->velocity[i].w = 0;
            layer->alpha[i] = 0;
            layer->timer[i] = (short)randomBelow(10);
            ++layer->phase[i];
            break;
        case 1:
            if (stageWind) {
                scaleXYZ(&drift, &stageWind->velocity, 8);
                addVector(&layer->position[i], &layer->position[i], &drift);
            }
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            layer->alpha[i] = (unsigned char)(layer->timer[i] * 11);
            if (layer->timer[i] >= 7 && layer->timer[i] < 9)
                layer->alpha[i] += 100;
            if (layer->timer[i])
                --layer->timer[i];
            else
                layer->phase[i] = 0;
            if (distanceSquared(&layer->position[i], &snow->center) > 160000)
                layer->phase[i] = 0;
        }
    }
    drawSnowPoints(snow, layer);
}
