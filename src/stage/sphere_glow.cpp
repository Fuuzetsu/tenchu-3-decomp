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
#include "sphere_views.inl"
}

FixedSphere *createFixedSphere(const Vec4 *position, float radius, int rgba, short variant)
{
    FixedSphere *effect = (FixedSphere *)createTask(updateFixedSphere, 23000, sizeof(FixedSphere), "Sphere");
    if (effect) {
        effect->alternate = drawFixedSphere;
        effect->group = 17;
        copyVector(&effect->center, position);
        effect->radius = radius;
        effect->color = rgba & 0xffffff;
        effect->variant = variant;
        effect->alpha = (unsigned char)((rgba >> 24) & 255);
        effect->unknown7a = 0;
        effect->stop = 0;
        effect->extent[0] = effect->radius * 0.968f;
        effect->extent[1] = effect->radius * 0.866f;
        effect->extent[2] = effect->radius * 0.661f;
    }
    return effect;
}

void updateFixedSphere(void *task)
{
    FixedSphere *effect = (FixedSphere *)task;
    if ((stageSignals & EndStage) || effect->stop) {
        destroyTask((Task *)task);
        return;
    }
    if (!positionIsActive(&effect->center))
        return;
    if (distanceSquared(&effect->center, &primaryCamera->target) > 9000000 && !(gameFlags & SplitScreen))
        return;
    effect->extent[0] = effect->radius * 0.968f;
    effect->extent[1] = effect->radius * 0.866f;
    effect->extent[2] = effect->radius * 0.661f;
    drawFixedSphere(task);
}

void drawFixedSphere(void *task)
{
    FixedSphere *effect = (FixedSphere *)task;
#include "sphere_views.inl"
}
