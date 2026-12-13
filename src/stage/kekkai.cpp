#include "kekkai.h"
#include "screen.h"
#include "view.h"

void createKekkai(Vec4 *position, short duration)
{
    Kekkai *shield = (Kekkai *)createTask(updateKekkai, 20000, sizeof(Kekkai), "Kekkai");
    int i;
    shield->alternate = drawKekkai;
    shield->group = 17;
    copyVector(&shield->center, position);
    shield->stop = 0;
    shield->duration = duration;
    shield->frame = 0;
    shield->unknown36 = 0;
    shield->phase = 0;
    shield->radius = 400.0f;
    shield->innerAngle = 0.0f;
    shield->outerAngle = 0.0f;
    shield->color = 0xffffff;
    shield->emitAngle = 0.0f;
    shield->nextPoint = 0;
    for (i = 0; i < 16; ++i)
        shield->brightness[i] = 0;
    shield->spin = 0.0f;
    shield->scale = 0.0f;
    shield->opacity = 0;
}

#define SHIELD ((Kekkai *)data)
#define EMIT_BARRIER_POINT()                                                        \
    rotateY(&rotation, &identity, SHIELD->emitAngle);                                \
    setTranslation(&rotation, &SHIELD->center);                                    \
    applyMatrix(&SHIELD->position[SHIELD->nextPoint], &rotation, &delta);            \
    SHIELD->brightness[SHIELD->nextPoint] = 255;                                   \
    SHIELD->height[SHIELD->nextPoint] = 300.0f;                                    \
    SHIELD->angle[SHIELD->nextPoint] = SHIELD->emitAngle;                           \
    if (++SHIELD->nextPoint >= 16)                                                 \
        SHIELD->nextPoint = 0

void updateKekkai(void *data)
{
    int i;
    Matrix4 rotation;
    Vec4 delta;
    if ((stageSignals & EndStage) || SHIELD->stop) {
        destroyTask((Task *)data);
        return;
    }
    ++SHIELD->frame;
    if (SHIELD->duration > 0 && SHIELD->frame > SHIELD->duration) {
        SHIELD->stop = 1;
        return;
    }
    switch (SHIELD->phase) {
    case 0:
        if (SHIELD->alpha + 2 > 255)
            SHIELD->alpha = 255;
        else
            SHIELD->alpha += 2;
        SHIELD->radius -= 10.0f;
        if (0.0f > SHIELD->radius) {
            SHIELD->radius = 0.0f;
            ++SHIELD->phase;
        }
        break;
    case 1:
        SHIELD->radius += 40.0f;
        if (SHIELD->radius > 200.0f) {
            SHIELD->radius = 200.0f;
            ++SHIELD->phase;
        }
        break;
    case 2:
        SHIELD->innerAngle = wrapAngle(SHIELD->innerAngle + 0.008726646f);
        SHIELD->outerAngle = wrapAngle(SHIELD->outerAngle - 0.008726646f);
        SHIELD->emitAngle = wrapAngle(SHIELD->emitAngle + 0.034906585f);
        if (!(SHIELD->frame % 4)) {
            delta.x = 0.0f;
            delta.y = -25.0f;
            delta.z = 200.0f;
            delta.w = 1.0f;
            EMIT_BARRIER_POINT();
            delta.z = -200.0f;
            EMIT_BARRIER_POINT();
        }
        for (i = 0; i < 16; ++i) {
            if (SHIELD->brightness[i]) {
                SHIELD->height[i] -= 5.0f;
                if (SHIELD->brightness[i] > 8)
                    SHIELD->brightness[i] -= 8;
                else
                    SHIELD->brightness[i] = 0;
            }
        }
        SHIELD->spin = wrapAngle(SHIELD->spin + 0.17453292f);
        if (1.0f > SHIELD->scale) {
            SHIELD->scale += 0.03f;
            if (SHIELD->scale > 1.0f)
                SHIELD->scale = 1.0f;
        }
        if (SHIELD->opacity < 128) {
            SHIELD->opacity += 1;
            if (SHIELD->opacity > 128)
                SHIELD->opacity = 128;
        }
    }
    drawKekkai(data);
}

void drawKekkai(void *data)
{
    int p, count;
    float distanceX, dz, distanceSquared;
    if (!positionIsActive(&SHIELD->center))
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    else
        count = 1;
    for (p = 0; p < count; ++p) {
        distanceX = SHIELD->center.x - activeView->eye.x;
        dz = SHIELD->center.z - activeView->eye.z;
        distanceSquared = distanceX * distanceX + dz * dz;
        if (distanceSquared > 16000000.0f)
            continue;
        if (2250000.0f > distanceSquared) {
            drawKekkaiBase(SHIELD);
            drawKekkaiRing(SHIELD, 0);
        } else {
            drawKekkaiBase(SHIELD);
            drawKekkaiRing(SHIELD, 1);
        }
        drawKekkaiLight(SHIELD);
    }
}
