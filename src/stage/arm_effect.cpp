#include "arm_effect.h"
#include "effect_surface.h"
#include "lighting.h"
#include "screen.h"
#include "spark_jitter.h"

Task *createArmEffect(ModelLighting *model, float *health)
{
    ArmEffect *current = (ArmEffect *)createTask(updateArmEffect, 23000, sizeof(ArmEffect), "McArm");
    int i;
    if (current) {
        current->alternate = drawArmEffect;
        current->group = 17;
        current->model = model;
        current->health = health;
        jointPosition(&current->center, current->model, 18);
        copyVector(&current->previous, &current->center);
        current->visible = 0;
        current->color = 0x80581c;
        for (i = 0; i < 3; ++i) {
            current->loops.phase[i] = 0;
            current->loops.delay[i] = 0;
        }
        current->streaks.phase = 0;
        current->streaks.timer = 0;
    }
    return current;
}

void updateArmEffect(void *data)
{
    ArmEffect *current = (ArmEffect *)data;
    Vec4 from, tip;
    if ((stageSignals & EndStage) || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&from, current->model, 18);
    jointPosition(&tip, current->model, 19);
    subtractVector(&tip, &tip, &from);
    scaleXYZ(&tip, &tip, randomUnit());
    addVector(&current->center, &from, &tip);
    updateArmLoops(current, &current->loops);
    updateArmStreaks(current, &current->streaks);
    if (!current->visible)
        current->visible = 1;
    drawArmEffect(data);
    copyVector(&current->previous, &current->center);
}

void drawArmEffect(void *data)
{
    ArmEffect *current = (ArmEffect *)data;
    if (!current->visible)
        return;
    if (*current->health < 1)
        return;
    drawArmLoops(current, &current->loops);
    drawArmStreaks(current, &current->streaks);
}

void updateArmLoops(ArmEffect *effect, ArmLoops *bolt)
{
    enum { radius = 20 };
#include "orbit_arcs.inl"
}

void updateArmStreaks(ArmEffect *effect, ArmStreaks *streaks)
{
    int i;
    Vec4 delta;
    switch (streaks->phase) {
    case 0:
        if (streaks->timer)
            --streaks->timer;
        else {
            SPARK_JITTER(delta, 20);
            addVector(&streaks->center, &effect->center, &delta);
            for (i = 0; i < 8; ++i) {
                SPARK_JITTER(streaks->velocity[i], 8);
                copyVector(&streaks->ends[i][0], &streaks->center);
                addVector(&streaks->ends[i][1], &streaks->ends[i][0], &streaks->velocity[i]);
                streaks->alpha[i] = 200;
                streaks->life[i] = (short)(randomBelow(5) + 3);
            }
            streaks->timer = 8;
            ++streaks->phase;
        }
        break;
    case 1:
        if (streaks->timer) {
            for (i = 0; i < 8; ++i) {
                copyVector(&streaks->ends[i][0], &streaks->ends[i][1]);
                addVector(&streaks->ends[i][1], &streaks->ends[i][1], &streaks->velocity[i]);
                if (streaks->life[i])
                    --streaks->life[i];
            }
            --streaks->timer;
        } else {
            streaks->timer = (short)randomBelow(60);
            streaks->phase = 0;
        }
        break;
    }
}
