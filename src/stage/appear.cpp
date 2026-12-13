#include "appear.h"
#include "linkage.h"
#include "mission_event.h"

DATA_SECTION Vec4 appearPositions[6] = {
    {6096.6465f, -1200, -4413.132f, 1},
    {6022.489f, -1200, -4319.958f, 1},
    {5845.6987f, -1200, -4265.0503f, 1},
    {5898.795f, -1200, -4453.4126f, 1},
    {5817.479f, -1200, -4491.1377f, 1},
    {5979.8833f, -1200, -4600.851f, 1}
};

void createAppearGroup(short cut)
{
    int i;
    for (i = 0; i < 6; ++i)
        createAppearance(&appearPositions[i], cut);
}

Task *createAppearance(const Vec4 *position, short cut)
{
    Appearance *emitter;
    int i;
    emitter = (Appearance *)createTask(updateAppearance, 23000, sizeof(Appearance), "appear");
    if (emitter) {
        emitter->alternate = drawAppearance;
        emitter->group = 17;
        copyVector(&emitter->origin, position);
        emitter->life = 400;
        emitter->cut = cut;
        emitter->spot.phase = 0;
        emitter->ring.phase = 0;
        for (i = 0; i < 20; ++i)
            emitter->cloud.phase[i] = 0;
    }
    return emitter;
}

void updateAppearance(void *task)
{
    Appearance *effect = (Appearance *)task;
    if ((stageSignals & EndStage) || !effect->life || effect->cut != eventCut) {
        destroyTask((Task *)task);
        return;
    }
    stepAppearSpot(effect);
    stepAppearRing(effect);
    stepAppearCloud(effect);
    drawAppearance(task);
    if (effect->life)
        --effect->life;
}

void drawAppearance(void *task)
{
    Appearance *effect = (Appearance *)task;
    drawAppearSpot(effect);
    drawAppearRing(effect);
    drawAppearCloud(effect);
}

void stepAppearSpot(Appearance *effect)
{
    AppearSpot *spot = &effect->spot;
    switch (spot->phase) {
    case 0:
        spot->size = 150;
        spot->alpha = 0;
        spot->frame = 0;
        ++spot->phase;
        break;
    case 1:
        spot->alpha = (unsigned char)(120 + spot->frame * 2);
        ++spot->frame;
        if (spot->frame >= 30)
            spot->frame = 0;
    }
}

void stepAppearRing(Appearance *effect)
{
    AppearRing *emitter = &effect->ring;
    int i;
    switch (emitter->phase) {
    case 0:
        for (i = 0; i < 16; ++i)
            emitter->height[i] = sine(wrapAngle((i - effect->life / 2) / 3.1415927f)) * 50 - 120;
        emitter->alpha = 160;
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 16; ++i)
            emitter->height[i] = sine(wrapAngle((i - effect->life / 2) / 3.1415927f)) * 30 - 100;
    }
}

void stepAppearCloud(Appearance *effect)
{
    AppearCloud *emitter = &effect->cloud;
    int i;
    for (i = 0; i < 20; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            emitter->angle[i] = (-0.5f + randomUnit()) * 6.2831855f;
            emitter->radius[i] = randomUnit() * 140 + 100;
            emitter->spin[i] = -0.062831856f;
            emitter->speed[i] = -(randomUnit() * 5 + 5);
            emitter->size[i] = randomUnit() * 20 + 20;
            emitter->alpha[i] = 0;
            ++emitter->phase[i];
            break;
        case 1:
            emitter->spin[i] *= 0.96f;
            emitter->angle[i] = wrapAngle(emitter->angle[i] + emitter->spin[i]);
            emitter->radius[i] += emitter->speed[i];
            if (emitter->radius[i] > 30) {
                if (emitter->alpha[i] < 200)
                    emitter->alpha[i] += 4;
            } else if (emitter->alpha[i] >= 10) {
                emitter->alpha[i] -= 10;
            }
            emitter->size[i] += 0.4f;
            if (emitter->radius[i] < 10)
                emitter->phase[i] = 0;
            break;
        }
    }
}
