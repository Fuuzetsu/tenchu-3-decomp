#include "math_api.h"
#include "projection.h"
#include "smoke.h"
#include "stage_control.h"
#include "view.h"

int showAllSmoke(SmokeParticle *particle);

int startSceneSmoke(const Vec4 *anchor, const Vec4 *offset, SceneSmoke *out, int unused)
{
    SmokeWind *wind = createSmokeWind(0);
    out->wind = wind;
    out->emitter = createSmoke(anchor, offset, wind, 0);
    return 1;
}

int smokeInsideRegion(SmokeParticle *particle)
{
    SmokeEmitter *effect = particle->owner;
    SmokeBounds *bounds = &effect->bounds;
    if (particle->position.y < -200 && particle->position.y > -700 &&
        particle->position.x > bounds->minX && particle->position.x < bounds->maxX &&
        particle->position.z > bounds->minZ && particle->position.z < bounds->maxZ)
        return 1;
    return 0;
}

void resetSmoke(SmokeParticle *particle)
{
    SmokeEmitter *effect = particle->owner;
    particle->position.x = (randomUnit() - 0.5f) * 300 * 2;
    particle->position.y = randomUnit() * -220 + effect->center.y - 10;
    particle->position.z = (randomUnit() - 0.5f) * 300 * 2;
    particle->life = 255;
    particle->size = 3;
    particle->delay = randomBelow(20);
}

void moveSmoke(SmokeParticle *particle)
{
    SmokeEmitter *effect = particle->owner;
    float height;
    if (particle->delay < 0) {
        particle->life -= 2;
        if (particle->life < 0) {
            resetSmoke(particle);
            return;
        }
        addPosition(&particle->position, &effect->wind->velocity);
        particle->position.w = 1;
        particle->position.y -= 1;
        if (particle->position.x < -300)
            particle->position.x = 300;
        else if (particle->position.x > 300)
            particle->position.x = -300;
        height = particle->position.y - effect->center.y;
        if (height < -500)
            particle->position.y = effect->center.y + 10;
        else if (height > 300)
            particle->position.y = effect->center.y - 100;
        if (particle->position.z < -300)
            particle->position.z = 300;
        else if (particle->position.z > 300)
            particle->position.z = -300;
        if (particle->size <= 6)
            particle->size += 0.2f;
        if (!effect->hidden(particle))
            drawSmoke(particle);
    } else {
        --particle->delay;
    }
}

#define PLACE_SMOKE() \
    offset.x = FLOAT_COMPONENT(effect->center.x); \
    offset.z = FLOAT_COMPONENT(effect->center.z); \
    offset.y = offset.w = 0; \
    translateMatrix(&local, &identity, &offset); \
    multiplyMatrices(&local, &primaryView.viewProjection, &local); \
    setProjection(&local)

void updateSmoke(void *data)
{
    SmokeEmitter *effect = (SmokeEmitter *)data;
    Matrix4 local;
    Vec4 offset;
    float radius;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (!stageViewMode) {
        vectorToApi((ApiVector3 *)&effect->center, effect->anchor);
        radius = horizontalDistanceSquared(effect->anchor, &primaryCamera->eye);
        radius = radius < 90000 ? 100.0f : -100.0f;
        effect->center.x += sine(primaryCamera->angles.y) * radius;
        effect->center.z += cosine(primaryCamera->angles.y) * radius;
    }
    if (effect->wind->region) {
        RaisedArea *area = effect->wind->region;
        effect->bounds.minX = area->minX - 100 - effect->center.x;
        effect->bounds.maxX = area->maxX + 100 - effect->center.x;
        effect->bounds.minZ = area->minZ - 100 - effect->center.z;
        effect->bounds.maxZ = area->maxZ + 100 - effect->center.z;
        effect->bounds.top = effect->wind->top;
        effect->bounds.bottom = effect->wind->bottom;
        effect->hidden = smokeInsideRegion;
    } else {
        effect->hidden = showAllSmoke;
    }
    PLACE_SMOKE();
    for (i = 0; i < 32; ++i)
        moveSmoke(&effect->particles[i]);
}

void redrawSmoke(void *data)
{
    SmokeEmitter *effect = (SmokeEmitter *)data;
    Matrix4 local;
    Vec4 offset;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    PLACE_SMOKE();
    for (i = 0; i < 24; ++i) {
        if (!effect->hidden(&effect->particles[i]))
            drawSmoke(&effect->particles[i]);
    }
}

SmokeEmitter *createSmoke(const Vec4 *anchor, const Vec4 *offset, SmokeWind *wind, int unused)
{
    SmokeEmitter *effect = (SmokeEmitter *)createTask(updateSmoke, 24999, sizeof(SmokeEmitter), "SMOKE");
    int i;
    SmokeParticle *part;
    if (effect) {
        effect->anchor = anchor;
        effect->offset = offset;
        effect->wind = wind;
        effect->center.w = 0;
        for (i = 0; i < 32; ++i) {
            part = &effect->particles[i];
            part->position.w = 1;
            part->owner = effect;
            resetSmoke(part);
            part->delay = 0;
            part->size += randomUnit() * 3;
        }
        effect->alternate = redrawSmoke;
    }
    return effect;
}
