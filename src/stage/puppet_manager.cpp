#include "puppet.h"
#include "equipment.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION PuppetManager *puppetManager = 0;

void applyTimedEffect(Actor *actor, short duration, short delay, unsigned char flags, Actor *source)
{
    switch (actor->type->appearance) {
    case 13: case 14: case 40: case 42: case 43: case 53: case 54:
        return;
    }
    actor->effectTimer = gameFlags & Timing50Hz ? (duration + 2) * 60 * 50 / 60 : (duration + 2) * 60;
    actor->effectDelay = gameFlags & Timing50Hz ? delay * 50 / 60 : delay;
    attachPuppet(&actor->lighting, &actor->health, &actor->effectTimer);
    actor->effectFlags |= flags;
    actor->effectSource = isPlayerActor(actor) ? 0 : source;
}

PuppetEffect *attachPuppet(ModelLighting *model, float *health, short *duration)
{
    int i;
    for (i = 0; i < 10; ++i) {
        if (puppetManager->occupied[i] && model == puppetManager->effects[i]->model) {
            puppetManager->effects[i]->life = *duration;
            return puppetManager->effects[i];
        }
    }
    for (i = 0; i < 10; ++i) {
        if (!puppetManager->occupied[i]) {
            puppetManager->effects[i] = (PuppetEffect *)createPuppet(model, health, *duration);
            puppetManager->occupied[i] = 1;
            puppetManager->effects[i]->green = 1;
            puppetManager->effects[i]->duration = duration;
            return puppetManager->effects[i];
        }
    }
    return 0;
}

PuppetManager *initPuppets()
{
    PuppetManager *current = (PuppetManager *)createTask(updatePuppets, 0, sizeof(PuppetManager), "Pmana");
    int i;
    if (current) {
        current->group = 17;
        for (i = 0; i < 10; ++i) {
            current->effects[i] = 0;
            current->occupied[i] = 0;
        }
    }
    puppetManager = current;
    return puppetManager;
}

void updatePuppets(void *data)
{
    PuppetManager *current = (PuppetManager *)data;
    int i;
    if (stageSignals & 1) {
        puppetManager = 0;
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        if (current->occupied[i] && current->effects[i]->life <= 1)
            current->occupied[i] = 0;
    }
}
