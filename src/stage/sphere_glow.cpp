#include "sphere_glow.h"
#include "screen.h"
#include "view.h"

SphereGlow *createSphereGlow(Vec4 *source, float radius, int rgba, short variant)
{
    SphereGlow *effect = (SphereGlow *)createTask(updateSphereGlow, 23000, sizeof(SphereGlow), "Sphe2");
    if (effect) {
        effect->alternate = drawSphereGlow;
        effect->group = 17;
        effect->source = source;
        copyVector(&effect->center, effect->source);
        effect->radius = radius;
        effect->color = rgba & 0xffffff;
        effect->variant = variant;
        effect->alpha = (unsigned char)((rgba >> 24) & 255);
        effect->unknown7e = 0;
        effect->stop = 0;
        effect->extent[0] = effect->radius * 0.968f;
        effect->extent[1] = effect->radius * 0.866f;
        effect->extent[2] = effect->radius * 0.661f;
    }
    return effect;
}

void updateSphereGlow(void *task)
{
    SphereGlow *effect = (SphereGlow *)task;
    if ((stageSignals & EndStage) || effect->stop) {
        destroyTask((Task *)task);
        return;
    }
    copyVector(&effect->center, effect->source);
    if (!positionIsActive(&effect->center))
        return;
    if (distanceSquared(&effect->center, &primaryCamera->target) > 9000000 && !(gameFlags & SplitScreen))
        return;
    effect->extent[0] = effect->radius * 0.968f;
    effect->extent[1] = effect->radius * 0.866f;
    effect->extent[2] = effect->radius * 0.661f;
    drawSphereGlow(task);
}

void drawSphereGlow(void *task)
{
    SphereGlow *effect = (SphereGlow *)task;
    int numScreens = 1, screen;
    Vec4 delta;
    if (!positionIsActive(&effect->center))
        return;
    if (distanceSquared(&effect->center, &primaryCamera->target) > 9000000 && !(gameFlags & SplitScreen))
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        if (!screen)
            subtractVector(&delta, &primaryCamera->eye, &effect->center);
        else
            subtractVector(&delta, &secondaryCamera->eye, &effect->center);
        normalizedVector(&delta, &delta);
        scaleXYZ(&delta, &delta, effect->radius * 0.25f);
        addVector(&effect->slice[0], &effect->center, &delta);
        addVector(&effect->slice[1], &effect->slice[0], &delta);
        addVector(&effect->slice[2], &effect->slice[1], &delta);
        renderSphereGlow(effect, screen);
    }
}
