#include "fireworks.h"
#include "lighting.h"
#include "linkage.h"
#include "replay_effects.h"
#include "send_effect.h"

DATA_SECTION EffectFrameUV gEffectFrames[9] = {
    {3080, 512, 3320, 760}, {3336, 512, 3576, 760},
    {3592, 512, 3832, 760}, {3848, 512, 4088, 760},
    {3080, 768, 3320, 1016}, {3336, 768, 3576, 1016},
    {3592, 768, 3832, 1016}, {3848, 768, 4088, 1016},
    {3080, 1024, 3320, 1272}
};

DATA_SECTION TexturedPacket effectTileData[4] = {
    {{}, {}, {}, {{2048, 2056}, {3064, 2056}, {2048, 3064}, {3064, 3064}}, FixedUV | EnableBlend, 2},
    {{}, {}, {}, {{2048, 1024}, {3064, 1024}, {2048, 2056}, {3064, 2056}}, FixedUV | EnableBlend, 2},
    {{}, {}, {}, {{3320, 1016}, {3576, 1016}, {3320, 1288}, {3576, 1288}}, FixedUV | EnableBlend, 6},
    {{}, {}, {}, {{0, 3584}, {504, 3584}, {0, 4088}, {504, 4088}}, FixedUV | EnableBlend, 6}
};

DATA_SECTION short gEffectDelays[9] = {2, 2, 3, 3, 3, 4, 4, 5, 6};

Task *createGEffect(int count, Vec4 *position, Vec4 *color, Vec4 *second)
{
    FireworkSpark *dot;
    Firework *burst;
    int j;
    burst = (Firework *)createTask(updateGEffect, 23000, sizeof(Firework), "G-effe");
    burst->phase = 0;
    burst->age = 0;
    if (count > 20)
        count = 20;
    burst->count = count;
    burst->packetFlags = SmoothShading | EnableBlend;
    copyVector(&burst->position, position);
    copyVector(&burst->startColor, color);
    copyVector(&burst->endColor, second);
    burst->alternate = drawGEffect;
    burst->highlight.x = 0.8f;
    burst->highlight.y = 1.0f;
    burst->highlight.z = 1.0f;
    burst->highlight.w = 1.0f;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 9;
        packEffectPosition(event.value, position);
        event.value[3] = count;
        event.value[4] = ((unsigned char)second->x << 8) | (unsigned char)second->y;
        event.value[5] = ((unsigned char)second->z << 8) | (unsigned char)second->w;
        recordEffect(&event, 1);
    }
    resourcePool.allocate(&burst->particles, count * sizeof(FireworkSpark));
    dot = (FireworkSpark *)burst->particles;
    burst->angle = randomUnit() * 6.2831855f - 3.1415927f;
    burst->size = count + 20.0f;
    burst->alpha = 220.0f;
    burst->scale = 1.08f;
    burst->fade = 0.88f;
    burst->duration = 35;
    for (j = 0; j < count; ++j) {
        copyVector(&dot->position, position);
        dot->unknown2A = 0;
        dot->phase = 0;
        dot->delay = randomBelow(5);
        dot->progress = 0.0f;
        dot->rate = 1.0f / (randomBelow(15) + 20);
        ++dot;
    }
    return burst;
}

void updateGEffect(void *data)
{
    Firework *firework = (Firework *)data;
    FireworkSpark *dot = (FireworkSpark *)firework->particles;
    int i, theta;
    float base;
    if (stageSignals & EndStage) {
        resourcePool.release(&firework->particles);
        destroyTask(firework);
        return;
    }
    scaleXYZInPlace(&firework->highlight, 0.85f);
    addDynamicLight(&firework->position, &firework->highlight, 150.0f, 1, 0);
    for (i = 0; i < firework->count; ++i) {
        switch (dot->phase) {
        case 0:
            if (dot->delay-- > 0)
                break;
            theta = randomBelow(360);
            base = randomUnit() * 8.0f + 5.0f;
            dot->velocity.y = sineDegrees(theta) * base;
            base = cosineDegrees(theta) * base;
            theta = randomBelow(360);
            dot->velocity.x = sineDegrees(theta) * base;
            dot->velocity.z = cosineDegrees(theta) * base;
            dot->velocity.w = 0.0f;
            ++dot->phase;
        }
        ++dot;
    }
    if (!renderGEffect(firework, 3, effectTileData)) {
        resourcePool.release(&firework->particles);
        destroyTask(firework);
    }
}

void drawGEffect(void *data)
{
    Firework *firework = (Firework *)data;
    renderGEffect(firework, 2, effectTileData);
}
