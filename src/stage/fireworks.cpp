#include "audio.h"
#include "fireworks.h"
#include "stage.h"

Firework *createFirework(int count, const Vec4 *position, const Vec4 *start, const Vec4 *mid,
                         const Vec4 *end, float life, float speed, float size)
{
    Firework *burst = (Firework *)createTask(updateFirework, 23000, sizeof(Firework), "FireW");
    FireworkSpark *dot;
    int j;
    burst->phase = 0;
    burst->age = 0;
    if (count > 100)
        count = 100;
    burst->count = count;
    copyVector(&burst->position, position);
    copyVector(&burst->startColor, start);
    copyVector(&burst->midColor, mid);
    copyVector(&burst->endColor, end);
    scaleXYZ(&burst->highlight, start, 1.5f);
    burst->alternate = drawFirework;
    burst->highlight.w = 1.0f;
    playPositionSound(77, position);
    resourcePool.allocate(&burst->particles, count * sizeof(FireworkSpark));
    dot = (FireworkSpark *)burst->particles;
    burst->angle = randomUnit() * 6.2831855f;
    burst->size = size;
    burst->alpha = 220.0f;
    burst->scale = 0.958f;
    burst->fade = 0.85f;
    for (j = 0; j < count; ++j) {
        copyVector(&dot->position, position);
        dot->unknown2A = 0;
        dot->phase = 0;
        dot->progress = 0.0f;
        dot->rate = 1.0f / (randomUnit() * 10.0f + life);
        dot->velocity.x = FLOAT_COMPONENT(speed);
        ++dot;
    }
    return burst;
}

void updateFirework(void *data)
{
    Firework *firework = (Firework *)data;
    FireworkSpark *dot = (FireworkSpark *)firework->particles;
    int i, theta;
    float base;
    Vec4 normal;
    if (stageSignals & EndStage) {
        resourcePool.release(&firework->particles);
        destroyTask(firework);
        return;
    }
    for (i = 0; i < firework->count; ++i) {
        switch (dot->phase) {
        case 0:
            theta = randomBelow(360);
            base = FLOAT_COMPONENT(dot->velocity.x);
            dot->velocity.y = sineDegrees(theta) * base;
            base = cosineDegrees(theta) * base;
            theta = randomBelow(360);
            dot->age = 0;
            dot->velocity.x = sineDegrees(theta) * base;
            dot->velocity.z = cosineDegrees(theta) * base;
            dot->velocity.w = 0.0f;
            ++dot->phase;
            normalizedVector(&normal, &dot->velocity);
            addScaledVector(&dot->position, &normal, firework->size * 0.5f);
        }
        ++dot;
    }
    if (!renderFirework(firework, 3, effectTileData)) {
        resourcePool.release(&firework->particles);
        destroyTask(firework);
    }
}

void drawFirework(void *data)
{
    Firework *firework = (Firework *)data;
    renderFirework(firework, 2, effectTileData);
}

// The first velocity step is already included at time zero.
void sparkPosition(Vec4 *out, const Vec4 *start, const Vec4 *velocity, float gravity, float drag, float time)
{
    int frames = (int)time;
    float sum = 1.0f, factor = 1.0f;
    Vec4 scaled;
    int i;
    for (i = 0; i < frames; ++i) {
        factor *= drag;
        sum += factor;
    }
    scaleXYZ(&scaled, velocity, sum);
    addVector(out, &scaled, start);
    out->y += gravity * 0.5f * time * time;
}

Firework *createFireworkTrail(const Vec4 *position, int duration)
{
    Firework *burst = (Firework *)createTask(updateFireworkTrail, 23000, sizeof(Firework), "FireW2");
    FireworkPuff *dot;
    int j;
    burst->alpha = 220.0f;
    burst->phase = 0;
    burst->duration = duration;
    burst->age = 0;
    burst->size = 300.0f;
    burst->scale = 0.8f;
    burst->angle = randomUnit() * 3.1415927f;
    copyVector(&burst->position, position);
    copyVector(&burst->trailEnd, position);
    zeroVector(&burst->velocity);
    burst->alternate = drawFireworkTrail;
    playPositionSound(76, position);
    burst->count = (duration >> 2) + 1;
    resourcePool.allocate(&burst->particles, burst->count * sizeof(FireworkPuff));
    dot = (FireworkPuff *)burst->particles;
    for (j = 0; j < burst->count; ++j) {
        dot->delay = j << 2;
        dot->angle = randomUnit() * 3.1415927f;
        dot->size = 10.0f;
        dot->alpha = 48.0f;
        dot->life = 90.0f;
        dot->phase = 0;
        ++dot;
    }
    return burst;
}

void updateFireworkTrail(void *data)
{
    Firework *effect = (Firework *)data;
    FireworkPuff *point = (FireworkPuff *)effect->particles;
    int result, j;
    if (stageSignals & EndStage) {
        resourcePool.release(&effect->particles);
        destroyTask(effect);
        return;
    }
    switch (effect->phase) {
    case 0:
        effect->startColor.x = 128.0f;
        effect->startColor.y = 128.0f;
        effect->startColor.z = 128.0f;
        effect->startColor.w = 128.0f;
        effect->velocity.y = -50.0f;
        ++effect->phase;
    case 1:
        for (j = 0; j < effect->count; ++j) {
            switch (point->phase) {
            case 0:
                if (point->delay-- > 0)
                    break;
                ++point->phase;
                copyVector(&point->position, &effect->position);
            }
            ++point;
        }
        if (effect->duration-- < 0) {
            effect->duration = 0;
            ++effect->phase;
        }
    }
    result = renderFireworkTrail(effect, 3, effectTileData);
    if (!result) {
        resourcePool.release(&effect->particles);
        destroyTask(effect);
    }
}

void drawFireworkTrail(void *data)
{
    Firework *trail = (Firework *)data;
    renderFireworkTrail(trail, 2, effectTileData);
}
