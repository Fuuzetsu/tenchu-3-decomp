#include "effect_surface.h"
#include "mission_event.h"
#include "spotlight.h"
#include "view.h"

Spotlight *createSpotlight(const Vec4 *from, const Vec4 *to, float nearRadius, float farRadius, unsigned color)
{
    Spotlight *light = (Spotlight *)createTask(updateSpotlight, 23000, sizeof(Spotlight), "SpotL");
    if (light) {
        light->alternate = drawSpotlight;
        light->group = 17;
        copyVector(&light->origin, from);
        subtractVector(&light->axis, to, from);
        light->nearRadius = FLOAT_COMPONENT(nearRadius);
        light->farRadius = FLOAT_COMPONENT(farRadius);
        light->color = color;
        light->stop = 0;
        light->cone.phase = 0;
        light->rings.phase = 0;
        light->spiral.phase = 0;
        light->drift = 0;
        light->spin = 0.01f;
    }
    return light;
}

void stopSpotlight(Spotlight *light)
{
    light->stop = 1;
}

void updateSpotlight(void *data)
{
    Spotlight *light = (Spotlight *)data;
    if ((stageSignals & EndStage) || light->stop) {
        destroyTask((Task *)data);
        return;
    }
    if (!positionIsActive(&light->origin))
        return;
    if (distanceSquared(&light->origin, &primaryCamera->target) > 9000000)
        return;
    if (currentStage == 26 && (missionFlags & SceneRunning) && stageEventIndex == 1 && eventCut >= 1)
        return;
    stepSpotCone(light, &light->cone);
    stepSpotRings(light, &light->rings);
    stepSpotSpiral(light, &light->spiral);
}

void drawSpotlight(void *data)
{
    Spotlight *light = (Spotlight *)data;
    if (!positionIsActive(&light->origin))
        return;
    if (distanceSquared(&light->origin, &primaryCamera->target) > 9000000)
        return;
    if (currentStage == 26 && (missionFlags & SceneRunning))
        return;
    drawSpotCone(light, &light->cone);
    drawSpotRings(light, &light->rings);
    drawSpotSpiral(light, &light->spiral);
}

void stepSpotCone(Spotlight *light, SpotCone *cone)
{
    int i;
    Vec4 delta, tip;
    float theta;
    switch (cone->phase) {
    case 0:
        for (i = 0; i < 6; ++i) {
            theta = wrapAngle(i / 6.0f * 6.2831855f);
            delta.x = sine(theta) * light->nearRadius;
            delta.y = 0;
            delta.z = cosine(theta) * light->nearRadius;
            delta.w = 0;
            orientEffectPoint(&cone->nearEdge[i], &light->origin, &delta, &light->axis);
            delta.x = sine(theta) * light->farRadius;
            delta.y = 0;
            delta.z = cosine(theta) * light->farRadius;
            delta.w = 0;
            addVector(&tip, &light->origin, &light->axis);
            orientEffectPoint(&cone->farEdge[i], &tip, &delta, &light->axis);
        }
        ++cone->phase;
    }
    drawSpotCone(light, cone);
}

void drawSpotCone(Spotlight *light, SpotCone *cone)
{
    if (!cone->phase)
        return;
    renderSpotCone(light, cone);
}

void stepSpotRings(Spotlight *light, SpotRings *rings)
{
    int i;
    switch (rings->phase) {
    case 0:
        for (i = 0; i < 10; ++i)
            rings->distance[i] = i / 10.0f;
        rings->ratio = light->farRadius / light->nearRadius;
        rings->alpha = (unsigned char)(light->color >> 24);
        ++rings->phase;
        // Fall through to the first advance.
    case 1:
        for (i = 0; i < 10; ++i) {
            rings->distance[i] += light->drift;
            if (rings->distance[i] >= 1)
                rings->distance[i] -= 1;
        }
    }
    drawSpotRings(light, rings);
}

void drawSpotRings(Spotlight *light, SpotRings *rings)
{
    if (!rings->phase)
        return;
    renderSpotRings(light, rings);
}

void stepSpotSpiral(Spotlight *light, SpotSpiral *spiral)
{
    int i;
    switch (spiral->phase) {
    case 0:
        for (i = 0; i < 20; ++i) {
            spiral->distance[i] = i / 20.0f;
            spiral->angle[i] = wrapAngle(i / 5.0f * 6.2831855f);
        }
        spiral->ratio = light->farRadius / light->nearRadius;
        spiral->alpha = (unsigned char)(light->color >> 24);
        ++spiral->phase;
        // Fall through to the first advance.
    case 1:
        for (i = 0; i < 20; ++i) {
            spiral->angle[i] = wrapAngle(spiral->angle[i] + light->spin);
            spiral->radius[i] = light->nearRadius * 2 +
                light->nearRadius * spiral->ratio * spiral->distance[i] * 0.2f;
        }
    }
    drawSpotSpiral(light, spiral);
}

void drawSpotSpiral(Spotlight *light, SpotSpiral *spiral)
{
    if (!spiral->phase)
        return;
    renderSpotSpiral(light, spiral);
}

void createStage6Spotlights()
{
    Vec4 from, to;
    if (currentStage == 6) {
        from.x = 2485;
        from.y = -6181;
        from.z = -1901;
        from.w = 1;
        to.x = 2634;
        to.y = -6088;
        to.z = -1876;
        to.w = 1;
        createSpotlight(&from, &to, 12, 36, 0x10202080);
        from.x = 2485;
        from.y = -6181;
        from.z = -2036;
        from.w = 1;
        to.x = 2634;
        to.y = -6088;
        to.z = -2052;
        to.w = 1;
        createSpotlight(&from, &to, 12, 36, 0x10202080);
    }
}
