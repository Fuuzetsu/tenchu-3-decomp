#include "block_pool.h"
#include "flame_effects.h"
#include "stage.h"

extern "C" void *memset(void *dest, int value, unsigned size);

#define INIT_FLAMES(draw) \
        effect->alternate = draw; \
        effect->group = 17; \
        effect->positions = positions; \
        effect->lightIds = lights; \
        effect->count = count; \
        effect->capacity = capacity; \
        effect->flags = flags

#define ALLOCATE(layer) resourcePool.allocate((void **)&effect->layer, effect->capacity * sizeof(*effect->layer))
#define CLEAR(layer) memset(effect->layer, 0, effect->capacity * sizeof(*effect->layer))
#define RELEASE(layer) resourcePool.release((void **)&effect->layer)

CandleTask *createCandles(Vec4 *positions, short *lights, short *count, short capacity, short flags)
{
    CandleTask *effect = (CandleTask *)createTask(updateCandles, 23000, sizeof(CandleTask), "Candle");
    if (effect) {
        INIT_FLAMES(drawCandles);
        ALLOCATE(fire);
        ALLOCATE(core);
        ALLOCATE(glow);
        ALLOCATE(smoke);
        CLEAR(fire);
        CLEAR(core);
        CLEAR(glow);
        CLEAR(smoke);
    }
    return effect;
}

TorchTask *createTorches(Vec4 *positions, short *lights, short *count, short capacity, short flags)
{
    TorchTask *effect = (TorchTask *)createTask(updateTorches, 23000, sizeof(TorchTask), "Torch");
    if (effect) {
        INIT_FLAMES(drawTorches);
        ALLOCATE(fire);
        ALLOCATE(core);
        ALLOCATE(glow);
        ALLOCATE(smoke);
        CLEAR(fire);
        CLEAR(core);
        CLEAR(glow);
        CLEAR(smoke);
    }
    return effect;
}

LanternTask *createLanterns(Vec4 *positions, short *lights, short *count, short capacity, short flags)
{
    LanternTask *effect = (LanternTask *)createTask(updateLanterns, 23000, sizeof(LanternTask), "Lantn");
    if (effect) {
        INIT_FLAMES(drawLanterns);
        ALLOCATE(glow);
        ALLOCATE(particles);
        CLEAR(glow);
        CLEAR(particles);
    }
    return effect;
}

#undef INIT_FLAMES
#undef ALLOCATE
#undef CLEAR

#define CANDLE_LAYERS(action) \
    for (int i = 0; i < *effect->count; ++i) { \
        if (effect->flags & 1) action##CandleFire(effect, &effect->fire[i], i); \
        if (effect->flags & 2) action##CandleCore(effect, &effect->core[i], i); \
        if (effect->flags & 12) action##CandleGlow(effect, &effect->glow[i], i); \
        if (effect->flags & 16) action##CandleSmoke(effect, &effect->smoke[i], i); \
    }

// The torch's two fire layers share one enable bit.
#define TORCH_LAYERS(action) \
    for (int i = 0; i < *effect->count; ++i) { \
        if (effect->flags & 1) action##TorchFire(effect, &effect->fire[i], i); \
        if (effect->flags & 1) action##TorchCore(effect, &effect->core[i], i); \
        if (effect->flags & 4) action##TorchGlow(effect, &effect->glow[i], i); \
        if (effect->flags & 16) action##TorchSmoke(effect, &effect->smoke[i], i); \
    }

#define LANTERN_LAYERS(action) \
    for (int i = 0; i < *effect->count; ++i) { \
        if (effect->flags & 4) action##LanternGlow(effect, &effect->glow[i], i); \
        if (effect->flags & 16) action##LanternParticles(effect, &effect->particles[i], i); \
    }

void updateCandles(void *task)
{
    CandleTask *effect = (CandleTask *)task;
    if (stageSignals & EndStage) {
        RELEASE(fire);
        RELEASE(core);
        RELEASE(glow);
        RELEASE(smoke);
        destroyTask((Task *)task);
        return;
    }
    CANDLE_LAYERS(update)
    drawCandles(task);
}

void drawCandles(void *task)
{
    CandleTask *effect = (CandleTask *)task;
    CANDLE_LAYERS(draw)
}

void updateTorches(void *task)
{
    TorchTask *effect = (TorchTask *)task;
    if (stageSignals & EndStage) {
        RELEASE(fire);
        RELEASE(core);
        RELEASE(glow);
        RELEASE(smoke);
        destroyTask((Task *)task);
        return;
    }
    TORCH_LAYERS(update)
    drawTorches(task);
}

void drawTorches(void *task)
{
    TorchTask *effect = (TorchTask *)task;
    TORCH_LAYERS(draw)
}

void updateLanterns(void *task)
{
    LanternTask *effect = (LanternTask *)task;
    if (stageSignals & EndStage) {
        RELEASE(glow);
        RELEASE(particles);
        destroyTask((Task *)task);
        return;
    }
    LANTERN_LAYERS(update)
    drawLanterns(task);
}

void drawLanterns(void *task)
{
    LanternTask *effect = (LanternTask *)task;
    LANTERN_LAYERS(draw)
}
