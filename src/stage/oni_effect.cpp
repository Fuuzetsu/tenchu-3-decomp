#include "gero.h"
#include "model_draw.h"
#include "oni_effect.h"
#include "screen.h"
#include "stage_resources.h"

void createOniEffects(ModelLighting *model, float *health)
{
    createOniBands(model, health);
    createOniDrop(model, health);
    createOniFire(model, health);
}

OniDrop *createOniDrop(ModelLighting *model, float *health)
{
    OniDrop *current = (OniDrop *)createTask(updateOniDrop, 23000, sizeof(OniDrop), "oniBL");
    if (current) {
        current->alternate = drawOniDrop;
        current->group = 17;
        jointPosition(&current->previous, model, 15);
        current->model = model;
        current->health = health;
        current->phase = 0;
    }
    return current;
}

void updateOniDrop(void *data)
{
    OniDrop *current = (OniDrop *)data;
    if ((stageSignals & EndStage) || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    if (!oniEffectVisible(current->model, *current->health))
        return;
    switch (current->phase) {
    case 0:
        jointPosition(&current->position, current->model, 15);
        current->position.w = 1;
        subtractVector(&current->velocity, &current->position, &current->previous);
        current->velocity.w = 0;
        scaleXYZ(&current->velocity, &current->velocity, 0.5f);
        current->height = current->position.y - current->model->position.y;
        current->splashed = 0;
        current->delay = (short)randomBelow(180);
        ++current->phase;
        break;
    case 1:
        current->velocity.y += 0.5f;
        addVector(&current->position, &current->position, &current->velocity);
        current->height += current->velocity.y;
        if (current->delay) {
            if (current->height >= 0) {
                if (!current->splashed) {
                    current->splashed = 1;
                    createOniMist(&current->position);
                }
                --current->delay;
            }
        } else {
            jointPosition(&current->previous, current->model, 15);
            current->phase = 0;
        }
    }
    drawOniDrop(data);
}

int oniEffectVisible(ModelLighting *model, float health)
{
    if ((model->submittedFrame == renderFrame) == 0)
        return 0;
    if (stageLayout == 1) {
        if (currentStage == 8)
            return 1;
        if (currentStage == 9)
            return 0;
    }
    if (health < 1)
        return 0;
    return 1;
}

void drawOniDrop(void *data)
{
    OniDrop *current = (OniDrop *)data;
    int count = 1, i;
    if (!oniEffectVisible(current->model, *current->health))
        return;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (current->height < 0)
            renderOniDrop(current, i);
    }
}

void createOniBands(ModelLighting *model, float *health)
{
    createOniBand(model, health, 0);
    createOniBand(model, health, -2);
    createOniBand(model, health, -4);
    createOniBand(model, health, -6);
    createOniBand(model, health, -8);
    createOniBand(model, health, -10);
    createOniBand(model, health, -12);
    createOniBand(model, health, -14);
    createOniBand(model, health, -16);
    createOniBand(model, health, -18);
}

OniBand *createOniBand(ModelLighting *model, float *health, float offset)
{
    OniBand *current = (OniBand *)createTask(updateOniBand, 23000, sizeof(OniBand), "snake");
    if (current) {
        current->alternate = drawOniBand;
        current->group = 17;
        current->model = model;
        current->health = health;
        current->offset = offset;
        current->phase = 0;
    }
    return current;
}

void updateOniBand(void *data)
{
    OniBand *current = (OniBand *)data;
    if ((stageSignals & EndStage) || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    if (!oniEffectVisible(current->model, *current->health))
        return;
    switch (current->phase) {
    case 0:
        current->period = randomUnit() + 5;
        current->time = randomUnit() * 5;
        current->radius = sine(wrapAngle(current->time / current->period * 6.2831855f)) * 3 + 8;
        current->angle = wrapAngle(randomUnit() * 6.2831855f);
        current->spin = (randomUnit() + -0.5f) * 0.1f;
        current->tile = (short)randomBelow(4);
        current->pulsePeriod = randomUnit() * 3 + 3;
        current->pulseTime = randomUnit() * 3;
        current->pulse = sine(wrapAngle(current->pulseTime / current->pulsePeriod * 6.2831855f)) + 1;
        current->tileTimer = 0;
        ++current->phase;
        break;
    case 1:
        current->time += 0.1f;
        if (current->time >= current->period)
            current->time -= current->period;
        current->radius = sine(wrapAngle(current->time / current->period * 6.2831855f)) * 3 + 8;
        current->angle = wrapAngle(current->angle + current->spin);
        current->tileTimer = (short)((current->tileTimer + 1) & 7);
        if (!current->tileTimer)
            ++current->tile;
        if (current->tile >= 4)
            current->tile = 0;
        current->pulseTime += 0.1f;
        if (current->pulseTime >= current->pulsePeriod)
            current->pulseTime -= current->pulsePeriod;
        current->pulse = sine(wrapAngle(current->pulseTime / current->pulsePeriod * 6.2831855f)) + 1;
    }
    drawOniBand(data);
}

extern int effectViewIndex;

void drawOniBand(void *data)
{
    OniBand *current = (OniBand *)data;
    int count = 1, i;
    if (!oniEffectVisible(current->model, *current->health))
        return;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderOniBand(current);
    }
}
