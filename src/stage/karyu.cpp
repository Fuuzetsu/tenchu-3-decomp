#include "karyu.h"
#include "send_effect.h"

Task *createKaryu(Vec4 *position)
{
    Karyu *emitter;
    int i, arm;
    RECORD_POINT_EFFECT(30, position);
    emitter = (Karyu *)createTask(updateKaryu, 23000, sizeof(Karyu), "Karyu");
    if (emitter) {
        emitter->alternate = drawKaryu;
        emitter->group = 17;
        copyVector(&emitter->center, position);
        emitter->life = 110;
        emitter->phase = 0;
        for (arm = 0; arm < 8; ++arm) {
            copyVector(&emitter->points[arm], position);
            emitter->angle[arm] = 0;
            for (i = 0; i < 24; ++i) {
                emitter->fire[arm].angle[i] = 0;
                emitter->fire[arm].phase[i] = 0;
            }
            for (i = 0; i < 16; ++i) {
                emitter->smoke[arm].angle[i] = 0;
                emitter->smoke[arm].phase[i] = 0;
            }
        }
        emitter->ring.angle = 0;
        emitter->ring.phase = 0;
        emitter->flash.phase = 0;
    }
    return emitter;
}

void updateKaryu(void *task)
{
    Karyu *emitter = (Karyu *)task;
    int i;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->radius = 0;
        emitter->speed = 7;
        emitter->spin = 0.03f;
        for (i = 0; i < 8; ++i) {
            emitter->angle[i] = wrapAngle(i * 0.7853982f);
            copyVector(&emitter->points[i], &emitter->center);
        }
        ++emitter->phase;
        break;
    case 1:
        emitter->speed *= 0.99f;
        emitter->spin *= 0.98f;
        if (emitter->radius < 400)
            emitter->radius += emitter->speed;
        for (i = 0; i < 8; ++i) {
            if (emitter->radius < 400)
                emitter->angle[i] = wrapAngle(emitter->angle[i] + emitter->spin);
            copyVector(&emitter->points[i], &emitter->center);
            emitter->points[i].x += sine(emitter->angle[i]) * emitter->radius;
            emitter->points[i].z += cosine(emitter->angle[i]) * emitter->radius;
            updateKaryuFire(emitter, &emitter->fire[i], i);
            if (emitter->life > 0)
                updateKaryuSmoke(emitter, &emitter->smoke[i], i);
        }
        if (emitter->life > 50)
            updateKaryuRing(emitter, &emitter->ring);
        if (emitter->life > 95)
            updateKaryuFlash(emitter, &emitter->flash);
    }
    if (emitter->life)
        --emitter->life;
}

void drawKaryu(void *task)
{
    Karyu *emitter = (Karyu *)task;
    int i;
    if (!emitter->phase)
        return;
    for (i = 0; i < 8; ++i) {
        drawKaryuFire(emitter, &emitter->fire[i], i);
        if (emitter->life > 0)
            drawKaryuSmoke(emitter, &emitter->smoke[i], i);
    }
    if (emitter->life > 50)
        drawKaryuRing(emitter, &emitter->ring);
    if (emitter->life > 95)
        drawKaryuFlash(emitter, &emitter->flash);
}
