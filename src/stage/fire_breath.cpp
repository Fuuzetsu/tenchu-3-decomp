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

void stepFireBreath(FireBreath *mist)
{
    Vec4 axis;
    int j;
    if (!mist->life) {
        fireBreaths->active[mist->slot] = 0;
        return;
    }
    enum { Lifetime = 40, Spread = 2, Growth = 2 };
#include "breath_particles.inl"
    drawFireBreath(mist);
    if (mist->life)
        --mist->life;
}

void drawFireBreath(FireBreath *flame)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderFireBreath(flame);
}
