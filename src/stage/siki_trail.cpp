#include "lighting.h"
#include "screen.h"
#include "siki_trail.h"

SikiTrail *createSikiTrail(ModelLighting *model, int joint, Vec4 *goal)
{
    SikiTrail *current = (SikiTrail *)createTask(updateSikiTrail, 23000, sizeof(SikiTrail), "SikiA");
    int i, index;
    if (current) {
        current->alternate = drawSikiTrail;
        current->group = 17;
        current->model = model;
        current->joint = joint;
        copyVector(&current->goal, goal);
        jointPosition(&current->origin, current->model, current->joint);
        for (i = 0; i < 8; ++i)
            copyVector(&current->point[i], &current->origin);
        current->reach = 0;
        current->phase = 0;
        current->strip.state = 0;
        for (index = 0; index < 8; ++index) {
            for (i = 0; i < 6; ++i)
                current->ripple.phase[index][i] = 0;
        }
    }
    return current;
}

void retractSikiTrail(SikiTrail *effect)
{
    effect->phase = 3;
}

void updateSikiTrail(void *data)
{
    SikiTrail *current = (SikiTrail *)data;
    float flat, gap;
    Vec4 offset;
    int i, j;
    if ((stageSignals & EndStage) || current->phase == 4 || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->origin, current->model, current->joint);
    switch (current->phase) {
    case 0:
        subtractVector(&current->velocity[0], &current->goal, &current->origin);
        normalizedVector(&current->velocity[0], &current->velocity[0]);
        scaleXYZ(&current->velocity[0], &current->velocity[0], 2);
        for (i = 1; i < 8; ++i)
            scaleXYZ(&current->velocity[i], &current->velocity[i - 1], 0.9f);
        ++current->phase;
        break;
    case 1:
        ++current->reach;
        if (current->reach >= truncateFloat(50))
            ++current->phase;
        for (i = 0; i < 8; ++i) {
            // Each segment pushes every point beyond it, accelerating on each push.
            for (j = i; j < 8; ++j) {
                normalizedVector(&offset, &current->velocity[i]);
                scaleXYZ(&offset, &offset, 0.025f);
                addVector(&current->velocity[i], &current->velocity[i], &offset);
                addVector(&current->point[j], &current->point[j], &current->velocity[i]);
            }
            if (!i) {
                gap = distanceXYZ(&current->point[i], &current->origin);
                if (gap > 50) {
                    subtractVector(&offset, &current->goal, &current->origin);
                    normalizedVector(&offset, &offset);
                    scaleXYZ(&offset, &offset, 50);
                    addVector(&current->point[i], &offset, &current->origin);
                }
            } else {
                gap = distanceXYZ(&current->point[i], &current->point[i - 1]);
                if (gap < current->reach * 2.0f) {
                    flat = distanceXZ(&current->point[i], &current->point[i - 1]);
                    for (j = i; j < 8; ++j)
                        current->point[j].y -= squareRoot(current->reach * current->reach * 4 - flat * flat);
                }
                if (gap > 50) {
                    subtractVector(&offset, &current->goal, &current->point[i - 1]);
                    normalizedVector(&offset, &offset);
                    scaleXYZ(&offset, &offset, 50);
                    addVector(&current->point[i], &offset, &current->point[i - 1]);
                }
            }
        }
        break;
    case 3:
        if (current->reach >= 2)
            current->reach -= 2;
        else
            ++current->phase;
        for (i = 0; i < 8; ++i) {
            if (!i) {
                subtractVector(&offset, &current->point[i], &current->origin);
                normalizedVector(&offset, &offset);
                scaleXYZ(&offset, &offset, current->reach);
                addVector(&current->point[i], &current->origin, &offset);
            } else {
                subtractVector(&offset, &current->point[i], &current->point[i - 1]);
                normalizedVector(&offset, &offset);
                scaleXYZ(&offset, &offset, current->reach);
                addVector(&current->point[i], &current->point[i - 1], &offset);
            }
        }
        break;
    }
    updateSikiStrip(current, &current->strip);
    updateSikiRipples(current, &current->ripple);
}

void drawSikiTrail(void *data)
{
    SikiTrail *current = (SikiTrail *)data;
    if (!current->phase)
        return;
    drawSikiStrip(current, &current->strip);
    drawSikiRipples(current, &current->ripple);
}

void updateSikiStrip(SikiTrail *effect, SikiStrip *strip)
{
    drawSikiStrip(effect, strip);
}

void updateSikiRipples(SikiTrail *effect, SikiRipple *mist)
{
    Vec4 base;
    int index, i;
    for (index = 0; index < 8; ++index) {
        for (i = 0; i < 6; ++i) {
            switch (mist->phase[index][i]) {
            case 0:
                if (!index)
                    copyVector(&base, &effect->origin);
                else
                    copyVector(&base, &effect->point[index - 1]);
                subtractVector(&mist->position[index][i], &effect->point[index], &base);
                scaleXYZ(&mist->position[index][i], &mist->position[index][i], randomUnit());
                addVector(&mist->position[index][i], &base, &mist->position[index][i]);
                mist->velocity[index][i].x = (randomUnit() + -0.5f) * 5;
                mist->velocity[index][i].y = (randomUnit() + -0.7f) * 5;
                mist->velocity[index][i].z = (randomUnit() + -0.5f) * 5;
                mist->velocity[index][i].w = 0;
                mist->radius[index][i] = randomUnit() * 10 + 18;
                mist->timer[index][i] = (short)randomBelow(32);
                mist->alpha[index][i] = (unsigned char)mist->timer[index][i];
                ++mist->phase[index][i];
                break;
            case 1:
                scaleXYZ(&mist->velocity[index][i], &mist->velocity[index][i], 0.95f);
                mist->velocity[index][i].y -= 0.05f;
                addVector(&mist->position[index][i], &mist->position[index][i], &mist->velocity[index][i]);
                mist->radius[index][i] -= 0.6f;
                if (mist->alpha[index][i] >= 1)
                    mist->alpha[index][i] -= 1;
                if (mist->timer[index][i])
                    --mist->timer[index][i];
                else if (effect->phase < 3 || effect->reach > 30)
                    mist->phase[index][i] = 0;
            }
        }
    }
    drawSikiRipples(effect, mist);
}
