#include "bo_blood.h"
#include "effect_surface.h"
#include "wind.h"

BoMarks *createBoMarks(const Vec4 *position, const Vec4 *normal, float ground)
{
    BoMarks *current = (BoMarks *)createTask(updateBoMarks, 23000, sizeof(BoMarks), "BOgbl");
    int i;
    if (current) {
        current->alternate = drawBoMarks;
        current->group = 17;
        copyVector(&current->center, position);
        copyVector(&current->normal, normal);
        current->ground = ground;
        for (i = 0; i < 6; ++i)
            current->phase[i] = 0;
        current->life = 100;
    }
    return current;
}

void updateBoMarks(void *data)
{
    BoMarks *decals = (BoMarks *)data;
    float x, rz;
    int tile, j;
    if ((stageSignals & EndStage) || !decals->life) {
        destroyTask((Task *)data);
        return;
    }
    for (tile = 0; tile < 6; ++tile) {
        switch (decals->phase[tile]) {
        case 0:
            decals->timer[tile] = (short)randomBelow(10);
            ++decals->phase[tile];
            break;
        case 1:
            if (decals->timer[tile])
                --decals->timer[tile];
            else
                ++decals->phase[tile];
            break;
        case 2:
            x = (randomUnit() + -0.5f) * 200;
            rz = (randomUnit() + -0.5f) * 200;
            for (j = 0; j < 4; ++j) {
                copyVector(&decals->corners[tile][j], &decals->center);
                decals->corners[tile][j].x += x;
                decals->corners[tile][j].z += rz;
            }
            x = randomUnit() * 30 + 30;
            decals->corners[tile][0].x -= x;
            decals->corners[tile][1].z -= x;
            decals->corners[tile][2].z += x;
            decals->corners[tile][3].x += x;
            for (j = 0; j < 4; ++j)
                alignEffectCorner(&decals->corners[tile][j], &decals->center,
                                  &decals->corners[tile][j], &decals->normal);
            if (decals->normal.y < 0.01f && decals->normal.y > -0.01f) {
                decals->drift[tile].x = 0;
                decals->drift[tile].y = 0.4f;
                decals->drift[tile].z = 0;
                decals->drift[tile].w = 0;
            }
            decals->tile[tile] = (short)randomBelow(12);
            decals->timer[tile] = 90;
            decals->alpha[tile] = (unsigned char)decals->timer[tile];
            ++decals->phase[tile];
            break;
        case 3:
            if (decals->timer[tile])
                --decals->timer[tile];
            decals->alpha[tile] = (unsigned char)decals->timer[tile];
        }
    }
    if (decals->life)
        --decals->life;
    drawBoMarks(data);
}

void drawBoMarks(void *data)
{
    BoMarks *current = (BoMarks *)data;
    renderBoMarks(current);
}

BoSteam *createBoSteam(const Vec4 *position)
{
    BoSteam *current = (BoSteam *)createTask(updateBoSteam, 23000, sizeof(BoSteam), "BOstm");
    int i;
    if (current) {
        current->alternate = drawBoSteam;
        current->group = 17;
        copyVector(&current->center, position);
        for (i = 0; i < 10; ++i)
            current->phase[i] = 0;
        current->life = 90;
    }
    return current;
}

void updateBoSteam(void *data)
{
    BoSteam *current = (BoSteam *)data;
    int i;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        switch (current->phase[i]) {
        case 0:
            current->timer[i] = (short)randomBelow(10);
            ++current->phase[i];
            break;
        case 1:
            if (current->timer[i])
                --current->timer[i];
            else
                ++current->phase[i];
            break;
        case 2:
            copyVector(&current->position[i], &current->center);
            current->position[i].x += (randomUnit() + -0.5f) * 200;
            current->position[i].z += (randomUnit() + -0.5f) * 200;
            current->velocity[i].x = 0;
            current->velocity[i].y = (randomUnit() + -1.0f) * 0.2f - 0.1f;
            current->velocity[i].z = 0;
            current->velocity[i].w = 0;
            current->tile[i] = (short)randomBelow(4);
            current->size[i] = randomUnit() * 30 + 30;
            current->timer[i] = 80;
            current->alpha[i] = (unsigned char)current->timer[i];
            ++current->phase[i];
            break;
        case 3:
            current->velocity[i].y -= 0.02f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (stageWind)
                addVector(&current->position[i], &current->position[i], &stageWind->velocity);
            current->size[i] += 1;
            if (current->timer[i])
                --current->timer[i];
            current->alpha[i] = (unsigned char)current->timer[i];
        }
    }
    if (current->life)
        --current->life;
    drawBoSteam(data);
}

void drawBoSteam(void *data)
{
    BoSteam *current = (BoSteam *)data;
    renderBoSteam(current);
}
