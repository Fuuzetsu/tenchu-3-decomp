#include "pool_area.h"
#include "mission_event.h"
#include "view.h"
#include "water_pillar.h"

#define RING_CORNERS(height) \
    current->corners[i][0].y = current->corners[i][1].y = \
        current->corners[i][2].y = current->corners[i][3].y = height; \
    current->corners[i][3].w = 1; \
    current->corners[i][2].w = 1; \
    current->corners[i][1].w = 1; \
    current->corners[i][0].w = 1; \
    current->phase[i] = 0

FallRings *createPoolRings(const Vec4 *center)
{
    FallRings *current = (FallRings *)createTask(updatePoolRings, 23000, sizeof(FallRings), "fallGr");
    int i;
    if (current) {
        if (currentStage == 4)
            current->areaMask = stage4EffectMask(center);
        else
            current->areaMask = 0;
        current->alternate = drawPoolRings;
        current->group = 17;
        copyVector(&current->center, center);
        current->center.w = 1;
        for (i = 0; i < 3; ++i) {
            RING_CORNERS(current->center.y);
        }
    }
    return current;
}

void updatePoolRings(void *data)
{
    FallRings *current = (FallRings *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000) {
        enum { brightness = 2, fade = 2, radius = 500, growth = 12 };
#include "fall_rings.inl"
        drawPoolRings(data);
    }
}

void drawPoolRings(void *data)
{
    FallRings *current = (FallRings *)data;
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000)
        renderFallRings(current);
}

FallRings *createFallRings(const Vec4 *center)
{
    FallRings *current = (FallRings *)createTask(updateFallRings, 23000, sizeof(FallRings), "fallGr");
    int i;
    if (current) {
        current->alternate = drawFallRings;
        current->group = 17;
        copyVector(&current->center, center);
        current->center.w = 1;
        for (i = 0; i < 3; ++i) {
            RING_CORNERS(current->position[i].y);
        }
    }
    return current;
}

void updateFallRings(void *data)
{
    FallRings *current = (FallRings *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (eventCut <= 4)
        return;
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000) {
        enum { brightness = 3, fade = 2, radius = 1000, growth = 24 };
#include "fall_rings.inl"
        drawFallRings(data);
    }
}

void drawFallRings(void *data)
{
    FallRings *current = (FallRings *)data;
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000)
        renderFallRings(current);
}

FallRipples *createPoolRipples(const Vec4 *center)
{
    FallRipples *current = (FallRipples *)createTask(updatePoolRipples, 23000, sizeof(FallRipples), "fallGr");
    int i;
    if (current) {
        if (currentStage == 4)
            current->areaMask = stage4EffectMask(center);
        else
            current->areaMask = 0;
        current->alternate = drawPoolRipples;
        current->group = 17;
        copyVector(&current->center, center);
        current->center.w = 1;
        for (i = 0; i < 3; ++i) {
            RING_CORNERS(current->center.y);
            current->frame = 0;
        }
    }
    return current;
}

void updatePoolRipples(void *data)
{
    FallRipples *current = (FallRipples *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000) {
        enum { radius = 300 };
#include "fall_ripple_step.inl"
        drawPoolRipples(data);
    }
}

void drawPoolRipples(void *data)
{
    FallRipples *current = (FallRipples *)data;
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000)
        renderPoolRipples(current);
}

FallRipples *createFallRipples(const Vec4 *center)
{
    FallRipples *current = (FallRipples *)createTask(updateFallRipples, 23000, sizeof(FallRipples), "fallGr");
    int i;
    if (current) {
        current->alternate = drawFallRipples;
        current->group = 17;
        copyVector(&current->center, center);
        current->center.w = 1;
        for (i = 0; i < 3; ++i) {
            RING_CORNERS(current->center.y);
            current->frame = 0;
        }
    }
    return current;
}

void updateFallRipples(void *data)
{
    FallRipples *current = (FallRipples *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000) {
        enum { radius = 600 };
#include "fall_ripple_step.inl"
        drawFallRipples(data);
    }
}

void drawFallRipples(void *data)
{
    FallRipples *current = (FallRipples *)data;
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000)
        renderFallRipples(current);
}

PillarRings *createPillarRings(const Vec4 *position)
{
    PillarRings *current = (PillarRings *)createTask(updatePillarRings, 23050, sizeof(PillarRings), "Hmn26");
    int i;
    if (current) {
        current->alternate = drawPillarRings;
        current->group = 17;
        copyVector(&current->center, position);
        current->center.y -= 10;
        for (i = 0; i < 3; ++i) {
            RING_CORNERS(current->center.y);
        }
        current->life = 100;
    }
    return current;
}

void updatePillarRings(void *data)
{
    PillarRings *current = (PillarRings *)data;
    int i;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    enum { brightness = 4, fade = 4, radius = 600, growth = 16 };
#define PILLAR_RINGS
#include "fall_rings.inl"
    if (current->life)
        --current->life;
    drawPillarRings(data);
}

void drawPillarRings(void *data)
{
    PillarRings *current = (PillarRings *)data;
    renderPillarRings(current);
}
