#include "kim_to.h"
#include "packet_api.h"
#include "screen.h"

extern int effectViewIndex;

#define COPY_KIM_SAMPLE(i) \
    copyVector(&ribbon->tip[0][i], &ribbon->tip[0][i - 1]); \
    copyVector(&ribbon->inner[0][i], &ribbon->inner[0][i - 1]); \
    copyVector(&ribbon->tip[1][i], &ribbon->tip[1][i - 1]); \
    copyVector(&ribbon->inner[1][i], &ribbon->inner[1][i - 1])

void updateKimRibbons(KimTo *effect, KimRibbons *ribbon)
{
    int i;
    Vec4 delta;
    jointPosition(&ribbon->tip[0][0], effect->model, 15);
    jointPosition(&ribbon->inner[0][0], effect->model, 14);
    jointPosition(&ribbon->tip[1][0], effect->model, 19);
    jointPosition(&ribbon->inner[1][0], effect->model, 18);
    subtractVector(&delta, &ribbon->tip[0][0], &ribbon->inner[0][0]);
    scaleXYZ(&delta, &delta, 0.5f);
    addVector(&ribbon->tip[0][0], &ribbon->tip[0][0], &delta);
    subtractVector(&delta, &ribbon->tip[1][0], &ribbon->inner[1][0]);
    scaleXYZ(&delta, &delta, 0.5f);
    addVector(&ribbon->tip[1][0], &ribbon->tip[1][0], &delta);
    switch (ribbon->phase) {
    case 0:
        for (i = 1; i < 6; ++i) {
            COPY_KIM_SAMPLE(i);
        }
        ribbon->subdivisions = 6;
        ++ribbon->phase;
        break;
    case 1:
        for (i = 5; i > 0; --i) {
            COPY_KIM_SAMPLE(i);
        }
    }
    drawKimRibbons(effect, ribbon);
}

void drawKimRibbons(KimTo *effect, KimRibbons *ribbon)
{
    int count = 1, i;
    if (!ribbon->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderKimRibbons(effect, ribbon);
    }
}

void updateKimRing(KimTo *effect, KimRing *ring)
{
    switch (ring->phase) {
    case 0:
        ring->radius = 80;
        ring->alpha = 20;
        ring->delay = 30;
        ++ring->phase;
        break;
    case 1:
        if (ring->delay) {
            --ring->delay;
        } else {
            copyVector(&ring->center, &effect->center);
            ring->center.y -= 5;
            ++ring->phase;
        }
        break;
    case 2:
        ring->radius += 40;
        if (ring->alpha >= 5)
            ring->alpha -= 5;
        else
            ring->phase = 0;
    }
    drawKimRing(effect, ring);
}

void drawKimRing(KimTo *effect, KimRing *ring)
{
    int count = 1, i;
    if (!ring->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        if (ring->phase > 1)
            renderKimRing(effect, ring);
    }
}

void updateKimDust(KimTo *effect, KimDust *dust)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 20; ++i) {
        switch (dust->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 80;
            delta.y = 0;
            delta.z = (randomUnit() + -0.5f) * 80;
            delta.w = 1;
            addVector(&dust->position[i], &effect->center, &delta);
            scaleXYZ(&dust->velocity[i], &delta, 0.1f);
            dust->tile[i] = (short)randomBelow(4);
            dust->radius[i] = 10;
            dust->alpha[i] = (unsigned char)randomBelow(40);
            ++dust->phase[i];
            break;
        case 1:
            scaleXYZ(&dust->velocity[i], &dust->velocity[i], 0.95f);
            dust->velocity[i].y -= 0.05f;
            addVector(&dust->position[i], &dust->position[i], &dust->velocity[i]);
            dust->radius[i] += 20;
            if (dust->alpha[i] >= 3)
                dust->alpha[i] -= 3;
            else
                dust->phase[i] = 0;
        }
    }
    drawKimDust(effect, dust);
}

void drawKimDust(KimTo *effect, KimDust *dust)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (i == 1)
            packetCursor = passPacket(packetCursor, 2);
        renderKimDust(effect, dust, i);
    }
}
