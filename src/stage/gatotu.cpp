#include "gatotu.h"
#include "linkage.h"
#include "replay_effects.h"

DATA_SECTION Gatotu *gatotuSlots[2] = {};

Gatotu *createGatotu(Actor *owner, int slot)
{
    Gatotu *current = (Gatotu *)createTask(updateGatotu, 23000, sizeof(Gatotu), "Gatotu");
    if (current) {
        current->group = 17;
        current->owner = owner;
        current->model = &owner->lighting;
        current->item = (EquipmentAttachment *)owner->attachment;
        current->fullCharge = 0;
        if (slot == 2)
            slot = 0;
        current->slot = (short)slot;
        current->phase = 0;
        current->chargeTime = 120;
        current->life = 35;
        createGatotuCharge(current);
    }
    gatotuSlots[slot] = current;
    return current;
}

void updateGatotu(void *data)
{
    Gatotu *current = (Gatotu *)data;
    if ((stageSignals & EndStage) || !current->life || (current->model->renderFlags & 0x400)) {
        gatotuSlots[current->slot] = 0;
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        if (current->chargeTime)
            --current->chargeTime;
        else {
            ++current->fullCharge;
            createGatotuRelease(current);
            ++current->phase;
        }
        break;
    case 1:
        if (current->life)
            --current->life;
        else
            ++current->phase;
        break;
    case 2:
        current->life = 0;
    }
}

void releaseGatotu(int slot)
{
    if (slot == 2)
        slot = 0;
    if (gatotuSlots[slot] && !gatotuSlots[slot]->phase) {
        createGatotuRelease(gatotuSlots[slot]);
        gatotuSlots[slot]->phase = 1;
    }
}

void cancelGatotu(int slot)
{
    if (slot == 2)
        slot = 0;
    if (gatotuSlots[slot])
        gatotuSlots[slot]->phase = 2;
}

GatotuCharge *createGatotuCharge(Gatotu *parent)
{
    GatotuCharge *current = (GatotuCharge *)createTask(updateGatotuCharge, 23000, sizeof(GatotuCharge), "GTTtm");
    int i;
    if (current) {
        current->alternate = drawGatotuCharge;
        current->group = 17;
        current->owner = parent->owner;
        current->model = parent->model;
        current->item = parent->item;
        current->release = &parent->phase;
        current->life = 20;
        for (i = 0; i < 32; ++i)
            current->smoke.phase[i] = 0;
        current->smoke.age = 0;
        current->glow.phase = 0;
        for (i = 0; i < 10; ++i) {
            current->sparks.angle[i] = 0;
            current->sparks.spin[i] = 0;
            current->sparks.phase[i] = 0;
        }
    }
    return current;
}

#define LAST_SAMPLE current->item->trail[(current->item->trailIndex - 1) & 7]

void updateGatotuCharge(void *data)
{
    GatotuCharge *current = (GatotuCharge *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    copyVector(&current->tip, &LAST_SAMPLE[1]);
    copyVector(&current->base, &LAST_SAMPLE[0]);
    if (*current->release && current->life)
        --current->life;
    updateGatotuSmoke(current, &current->smoke);
    updateGatotuGlow(current, &current->glow);
    updateGatotuSparks(current, &current->sparks);
}

void drawGatotuCharge(void *data)
{
    GatotuCharge *current = (GatotuCharge *)data;
    drawGatotuSmoke(current, &current->smoke);
    drawGatotuGlow(current, &current->glow);
    drawGatotuSparks(current, &current->sparks);
}

GatotuRelease *createGatotuRelease(Gatotu *parent)
{
    GatotuRelease *current = (GatotuRelease *)createTask(updateGatotuRelease, 23000, sizeof(GatotuRelease), "GTTtk");
    if (current) {
        current->alternate = drawGatotuRelease;
        current->group = 17;
        current->owner = parent->owner;
        current->model = parent->model;
        current->item = parent->item;
        current->fullCharge = parent->fullCharge;
        current->life = 30;
        current->flash.phase = 0;
        current->fan.phase = 0;
        current->beam.phase = 0;
    }
    return current;
}

void updateGatotuRelease(void *data)
{
    GatotuRelease *current = (GatotuRelease *)data;
    Vec4 axis;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    copyVector(&current->tip, &LAST_SAMPLE[1]);
    copyVector(&current->base, &LAST_SAMPLE[0]);
    if (current->life)
        --current->life;
    if (current->life == 15 || current->life == 10 || current->life == 5) {
        axis.x = 0;
        axis.y = -1;
        axis.z = 0;
        axis.w = 0;
        createWireEffect(&current->model->position, &axis, current->model);
    }
    if (current->life <= 15)
        updateGatotuFan(current, &current->fan);
    updateGatotuFlash(current, &current->flash);
    if (current->fullCharge && current->life <= 15)
        updateGatotuBeam(current, &current->beam);
}

void drawGatotuRelease(void *data)
{
    GatotuRelease *current = (GatotuRelease *)data;
    if (current->life <= 15)
        drawGatotuFan(current, &current->fan);
    drawGatotuFlash(current, &current->flash);
    if (current->fullCharge && current->life <= 15)
        drawGatotuBeam(current, &current->beam);
}
