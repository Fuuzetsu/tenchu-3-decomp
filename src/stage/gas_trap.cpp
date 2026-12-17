#include "stage_traps.h"
#include "actor_events.h"
#include "body_list.h"
#include "continue.h"
#include "linkage.h"
#include "replay_effects.h"
#include "screen.h"

DATA_SECTION Vec4 gasVent = {2187, -1600, -5638, 1};

GasTrap *createGasTrap(Vec4 *site)
{
    GasTrap *gas = (GasTrap *)createTask(updateGasTrap, 9150, sizeof(GasTrap), "Gus");
    if (gas) {
        gas->alternate = emptyTask;
        copyVector(&gas->position, site);
        zeroVector(&gas->rotation);
        gas->registered = 0;
        gas->phase = 0;
    }
    return gas;
}

void updateGasTrap(void *data)
{
    GasTrap *gas = (GasTrap *)data;
    if (stageSignals & EndStage)
        gas->phase = 100;
    switch (gas->phase) {
    case 0:
        initBody(gas, &gas->position, &gas->rotation, 100, -200, 13005);
        gas->bodyType = 0;
        gas->shape = 2;
        gas->damageFlags = 0x8f0020;
        gas->collisionFlags |= 1;
        gas->damage = 1;
        ++gas->phase;
        break;
    case 1:
        if (stageEffectFlags & 0x4000) {
            registerActor(gas);
            gas->registered = 1;
            assignActorSerial(gas);
            ++gas->phase;
        }
        break;
    case 2:
        playActorSound(9, gas);
        createSmokeBall(0, &gas->position);
        ++gas->phase;
    case 3:
        assignActorSerial(gas);
        gas->timer = (short)((gameFlags & Timing50Hz ? 50 : 60) * 5);
        ++gas->phase;
    case 4:
        if (--gas->timer < 0) {
            unregisterActor(gas);
            gas->registered = 0;
            gas->timer = (short)((gameFlags & Timing50Hz ? 50 : 60) * 2);
            ++gas->phase;
        }
        break;
    case 5:
        if (--gas->timer < 0)
            gas->phase = 1;
        break;
    case 100:
        if (gas->registered)
            unregisterActor(gas);
        destroyTask((Task *)data);
    }
}
