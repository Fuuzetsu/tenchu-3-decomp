#include "fire_breath.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION FireBreathManager *fireBreaths = 0;

void startFireBreathManager()
{
    FireBreathManager *fire = 0;
    int j;
    fire = (FireBreathManager *)createTask(updateFireBreaths, 23000, sizeof(FireBreathManager), "MFman");
    if (fire) {
        fire->alternate = drawFireBreaths;
        fire->group = 17;
        for (j = 0; j < 5; ++j)
            fire->active[j] = 0;
    }
    fireBreaths = fire;
}

void updateFireBreaths(void *data)
{
    FireBreathManager *fire = (FireBreathManager *)data;
    int j;
    if (stageSignals & EndStage) {
        fireBreaths = 0;
        destroyTask((Task *)data);
        return;
    }
    for (j = 0; j < 5; ++j) {
        if (fire->active[j])
            stepFireBreath(&fire->breath[j]);
    }
}

void drawFireBreaths(void *data)
{
    FireBreathManager *fire = (FireBreathManager *)data;
    int j;
    for (j = 0; j < 5; ++j) {
        if (fire->active[j])
            drawFireBreath(&fire->breath[j]);
    }
}

FireBreath *createFireBreath(ModelLighting *model, int duration)
{
    FireBreath *flame;
    int k, freeSlot;
    if (!fireBreaths)
        return 0;
    for (freeSlot = 0; freeSlot < 5; ++freeSlot) {
        if (!fireBreaths->active[freeSlot])
            break;
    }
    if (freeSlot == 5)
        return 0;
    fireBreaths->active[freeSlot] = 1;
    flame = &fireBreaths->breath[freeSlot];
    flame->model = model;
    flame->life = duration + 40;
    for (k = 0; k < 60; ++k) {
        flame->angle[k] = 0;
        flame->spin[k] = 0;
        flame->phase[k] = 0;
    }
    flame->slot = freeSlot;
    return flame;
}

void stopFireBreath(FireBreath *flame)
{
    if (fireBreaths->active[flame->slot])
        flame->life = 40;
}

void stepFireBreath(FireBreath *flame)
{
    Vec4 delta;
    int j;
    if (!flame->life) {
        fireBreaths->active[flame->slot] = 0;
        return;
    }
    for (j = 0; j < 60; ++j) {
        switch (flame->phase[j]) {
        case 0:
            jointPosition(&flame->origin, flame->model, 10);
            delta.x = -sine(flame->model->rotation.y) * 8;
            delta.y = 0;
            delta.z = -cosine(flame->model->rotation.y) * 8;
            delta.w = 0;
            addVector(&flame->position[j], &flame->origin, &delta);
            flame->velocity[j].x = -0.5f + randomUnit();
            flame->velocity[j].y = -0.7f + randomUnit();
            flame->velocity[j].z = -0.5f + randomUnit();
            flame->velocity[j].w = 0;
            scaleXYZ(&flame->velocity[j], &flame->velocity[j], 2);
            addVector(&flame->velocity[j], &flame->velocity[j], &delta);
            flame->angle[j] = (-0.5f + randomUnit()) * 6.2831855f;
            flame->spin[j] = (-0.5f + randomUnit()) * 0.05f;
            flame->timer[j] = randomBelow(40);
            flame->size[j] = randomUnit() * 5 + 2;
            flame->tile[j] = randomBelow(4);
            if (j < 30)
                flame->alpha[j] = (unsigned char)(120 - (40 - flame->timer[j]) * 2);
            else
                flame->alpha[j] = (unsigned char)(60 - (40 - flame->timer[j]));
            ++flame->phase[j];
            break;
        case 1:
            flame->velocity[j].y -= 0.05f;
            addVector(&flame->position[j], &flame->position[j], &flame->velocity[j]);
            flame->angle[j] = wrapAngle(flame->angle[j] + flame->spin[j]);
            if (flame->timer[j])
                --flame->timer[j];
            flame->size[j] += 2;
            if (!(flame->timer[j] % 5))
                ++flame->tile[j];
            if (flame->tile[j] > 3)
                flame->tile[j] = 0;
            if (j < 30 && flame->alpha[j] >= 2)
                flame->alpha[j] -= 2;
            else if (flame->alpha[j] >= 1)
                flame->alpha[j] -= 1;
            if (flame->life < 40 && flame->alpha[j] >= 1)
                flame->alpha[j] -= 1;
            if (!flame->timer[j] && flame->life > 40)
                flame->phase[j] = 0;
            break;
        }
    }
    drawFireBreath(flame);
    if (flame->life)
        --flame->life;
}

void drawFireBreath(FireBreath *flame)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderFireBreath(flame);
}
