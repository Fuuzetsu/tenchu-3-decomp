#include "life_effects.h"

// Both constructors reset the smoke slots, even though only LifeC
// updates and draws them.
#define INIT_LIFE() \
    emitter->life = 60; \
    emitter->mode = LifeStarting; \
    for (i = 0; i < 40; ++i) \
        emitter->sparks.phase[i] = 0; \
    for (i = 0; i < 20; ++i) \
        emitter->smoke.phase[i] = 0

Task *createLifeEffect(const Vec4 *position)
{
    LifeEffect *emitter;
    int i;
    emitter = (LifeEffect *)createTask(updateLifeEffect, 23000, sizeof(LifeEffect), "LifeC");
    if (emitter) {
        emitter->alternate = drawLifeEffect;
        emitter->group = 17;
        copyVector(&emitter->origin, position);
        INIT_LIFE();
    }
    return emitter;
}

void setLifeMode(Task *task, short mode)
{
    ((LifeEffect *)task)->mode = mode;
    ((LifeEffect *)task)->life = 20;
}

Task *createMysticEffect(const Vec4 *position, int variant)
{
    LifeEffect *emitter;
    int i;
    emitter = (LifeEffect *)createTask(updateMysticEffect, 23000, sizeof(LifeEffect), "Mystic");
    if (emitter) {
        emitter->alternate = drawMysticEffect;
        emitter->group = 17;
        copyVector(&emitter->origin, position);
        emitter->variant = variant;
        INIT_LIFE();
    }
    return emitter;
}

// Steady mode holds the timer at twenty. Only shutdown removes
// the task on reaching zero. The opening switches to steady mode.
#define ADVANCE_LIFE() \
    if ((stageSignals & EndStage) || (effect->mode == LifeStopping && !effect->life) || \
        !(missionFlags & 1)) { \
        destroyTask((Task *)task); \
        return; \
    } \
    if ((effect->mode == LifeStarting || effect->mode == LifeStopping) && effect->life) { \
        --effect->life; \
    } else { \
        effect->mode = LifeSteady; \
        effect->life = 20; \
    }

void updateLifeEffect(void *task)
{
    LifeEffect *effect = (LifeEffect *)task;
    ADVANCE_LIFE();
    stepLifeParticles(effect, &effect->sparks);
    stepLifeSmoke(effect, &effect->smoke);
    drawLifeEffect(task);
}

void drawLifeEffect(void *task)
{
    LifeEffect *effect = (LifeEffect *)task;
    drawLifeParticles(effect, &effect->sparks);
    drawLifeSmoke(effect, &effect->smoke);
}

void drawLifeParticles(LifeEffect *effect, LifeParticles *layer)
{
    if (effect->mode == LifeStarting && effect->life > 30)
        return;
    renderLifeParticles(effect, layer);
}

void drawLifeSmoke(LifeEffect *effect, LifeSmoke *layer)
{
    renderLifeSmoke(effect, layer);
}

void updateMysticEffect(void *task)
{
    LifeEffect *effect = (LifeEffect *)task;
    ADVANCE_LIFE();
    stepMysticParticles(effect, &effect->sparks);
    drawMysticEffect(task);
}

void drawMysticEffect(void *task)
{
    LifeEffect *effect = (LifeEffect *)task;
    drawMysticParticles(effect, &effect->sparks);
}

void drawMysticParticles(LifeEffect *effect, LifeParticles *layer)
{
    if (effect->mode == LifeStarting && effect->life > 30)
        return;
    renderMysticParticles(effect, layer);
}
