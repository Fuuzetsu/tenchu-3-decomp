#include "effect_surface.h"
#include "linkage.h"
#include "skill_effects.h"

DATA_SECTION short dashJoints[10] = {11, 12, 14, 16, 18, 19, 22, 23, 26, 27};

#define POSITION_SPARK()                                                                  \
    offset.x = sine(charge->angle[i]) * charge->radius[i];                               \
    offset.y = 0;                                                                        \
    offset.z = cosine(charge->angle[i]) * charge->radius[i];                             \
    offset.w = 0;                                                                        \
    orientEffectPoint(&charge->position[i], &charge->center, &offset, &charge->axis[i])

void updateRfsCharge(void *task)
{
    RfsCharge *charge = (RfsCharge *)task;
    int i;
    Vec4 offset;
    if ((stageSignals & EndStage) || !charge->life) {
        destroyTask((Task *)task);
        return;
    }
    jointPosition(&charge->center, charge->model, 4);
    for (i = 0; i < 10; ++i) {
        switch (charge->phase[i]) {
        case 0:
            charge->radius[i] = randomUnit() * 100;
            charge->speed[i] = charge->frame * 0.05f + 2;
            charge->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            charge->axis[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            charge->axis[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            charge->axis[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            charge->axis[i].w = 0;
            POSITION_SPARK();
            charge->size[i] = charge->frame * 0.05f + 1.5f;
            charge->alpha[i] = 0;
            ++charge->phase[i];
            break;
        case 1:
            if (charge->radius[i] >= charge->speed[i])
                charge->radius[i] -= charge->speed[i];
            else
                charge->phase[i] = 0;
            POSITION_SPARK();
            charge->alpha[i] = (unsigned char)truncateFloat(100 - charge->radius[i]);
            break;
        }
    }
    if (charge->life) {
        --charge->life;
        ++charge->frame;
    }
    drawRfsCharge(task);
}

#undef POSITION_SPARK

void updateRfsDash(void *task)
{
    RfsDash *echo = (RfsDash *)task;
    int slot;
    Vec4 delta;
    if ((stageSignals & EndStage) || !echo->life) {
        destroyTask((Task *)task);
        return;
    }
    for (slot = 0; slot < 10; ++slot)
        jointPosition(&echo->position[slot], echo->model, dashJoints[slot]);
    switch (echo->phase) {
    case 0:
        copyVector(&echo->previous, &echo->model->position);
        for (slot = 0; slot < 10; ++slot)
            copyVector(&echo->tail[slot], &echo->position[slot]);
        ++echo->phase;
        break;
    case 1:
        subtractVector(&delta, &echo->previous, &echo->position[0]);
        scaleXYZ(&delta, &delta, 20);
        for (slot = 0; slot < 10; ++slot) {
            addVector(&echo->tail[slot], &echo->position[slot], &delta);
            if (echo->life > 16)
                echo->alpha[slot] = 16;
            else
                echo->alpha[slot] = (unsigned char)(echo->life & 255);
        }
        copyVector(&echo->previous, &echo->position[0]);
        if (echo->life)
            --echo->life;
        break;
    }
    createDashDust(echo->model);
    drawRfsDash(task);
}
