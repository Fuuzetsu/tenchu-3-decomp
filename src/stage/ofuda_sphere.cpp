#include "effect_surface.h"
#include "ofuda_flight.h"
#include "screen.h"
#include "view.h"

OfudaSphere *createOfudaSphere(Vec4 *position)
{
    OfudaSphere *current = (OfudaSphere *)createTask(updateOfudaSphere, 23000, sizeof(OfudaSphere), "HudaB");
    int i;
    if (current) {
        current->alternate = drawOfudaSphere;
        current->group = 17;
        copyVector(&current->center, position);
        current->phase = 0;
        current->age = 0;
        current->closing = 0;
        for (i = 0; i < 4; ++i) {
            current->arcs.angle[i] = 0;
            current->arcs.delay[i] = 0;
            current->arcs.phase[i] = 0;
        }
    }
    return current;
}

void updateOfudaSphere(void *data)
{
    OfudaSphere *current = (OfudaSphere *)data;
    if ((stageSignals & EndStage) || (current->closing && !current->age)) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        current->radius = 0;
        current->glowRadius = 80;
        ++current->phase;
        break;
    case 1:
        if (current->age < 40) {
            current->radius += 1.2f;
            current->glowRadius -= 2;
            ++current->age;
        }
        if (current->closing)
            ++current->phase;
        break;
    case 2:
        current->radius -= 1.2f;
        current->glowRadius += 4;
        if (current->age >= 2)
            current->age -= 2;
        else
            current->age = 0;
    }
    current->sliceRadius[0] = current->radius * 0.968f;
    current->sliceRadius[1] = current->radius * 0.866f;
    current->sliceRadius[2] = current->radius * 0.661f;
    updateOfudaArcs(current, &current->arcs);
    drawOfudaSphere(data);
}

void drawOfudaSphere(void *data)
{
    OfudaSphere *current = (OfudaSphere *)data;
    int count = 1, i;
    Vec4 axis;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        renderOfudaSphere(current, i);
        if (!i)
            subtractVector(&axis, &primaryCamera->eye, &current->center);
        else
            subtractVector(&axis, &secondaryCamera->eye, &current->center);
        normalizedVector(&axis, &axis);
        scaleXYZ(&axis, &axis, current->radius * 0.25f);
        addVector(&current->slices[0], &current->center, &axis);
        addVector(&current->slices[1], &current->slices[0], &axis);
        addVector(&current->slices[2], &current->slices[1], &axis);
        renderOfudaArcs(current, &current->arcs, i);
    }
}

#define RANDOM_OFFSET() \
    jitter.x = (randomUnit() + -0.5f) * 3; \
    jitter.y = (randomUnit() + -0.5f) * 3; \
    jitter.z = (randomUnit() + -0.5f) * 3; \
    jitter.w = 0

void updateOfudaArcs(OfudaSphere *effect, OfudaArcs *arcs)
{
    int i, j;
    Vec4 offset, jitter;
    for (i = 0; i < 4; ++i) {
        switch (arcs->phase[i]) {
        case 0:
            if (arcs->delay[i])
                --arcs->delay[i];
            else {
                arcs->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
                arcs->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
                arcs->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
                arcs->rotation[i].w = 0;
                arcs->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
                arcs->point[i][0].x = (effect->radius - 10) * sine(arcs->angle[i]);
                arcs->point[i][0].z = (effect->radius - 10) * cosine(arcs->angle[i]);
                arcs->point[i][0].y = arcs->point[i][0].w = 0;
                orientEffectPoint(&arcs->point[i][0], &effect->center, &arcs->point[i][0], &arcs->rotation[i]);
                subtractVector(&offset, &effect->center, &arcs->point[i][0]);
                scaleXYZ(&offset, &offset, 0.08f);
                for (j = 1; j < 10; ++j) {
                    RANDOM_OFFSET();
                    addVector(&arcs->point[i][j], &arcs->point[i][j - 1], &offset);
                    addVector(&arcs->point[i][j], &arcs->point[i][j], &jitter);
                }
                arcs->width[i][0] = arcs->width[i][9] = 0.2f;
                for (j = 1; j < 9; ++j)
                    arcs->width[i][j] = randomUnit() * 0.7f + 0.5f;
                arcs->life[i] = (short)randomBelow(4);
                ++arcs->phase[i];
            }
            break;
        case 1:
            for (j = 1; j < 10; ++j) {
                RANDOM_OFFSET();
                addVector(&arcs->point[i][j], &arcs->point[i][j], &jitter);
            }
            if (arcs->life[i])
                --arcs->life[i];
            else {
                arcs->delay[i] = (short)randomBelow(20);
                arcs->phase[i] = 0;
            }
        }
    }
}
