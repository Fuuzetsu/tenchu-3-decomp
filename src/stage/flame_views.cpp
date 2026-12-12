#include "flame_effects.h"
#include "screen.h"

#define EACH_VIEW(draw) \
    if (gameFlags & SplitScreen) \
        count = 2; \
    for (i = 0; i < count; ++i) \
        draw

#define PARTICLE_VIEWS(name, owner, layer) \
    void draw##name(owner *task, layer *effect, int index) \
    { \
        int count = 1, i; \
        EACH_VIEW(render##name(task, effect, i)); \
    }
#define GLOW_VIEWS(name, owner) \
    void draw##name(owner *task, FlameGlow *effect, int index) \
    { \
        int count = 1, i; \
        if (!effect->phase) \
            return; \
        EACH_VIEW(render##name(task, effect, index, i)); \
    }

PARTICLE_VIEWS(CandleFire, CandleTask, FireParticles)
PARTICLE_VIEWS(CandleSmoke, CandleTask, SmokeParticles)
PARTICLE_VIEWS(TorchCore, TorchTask, TorchCore)
PARTICLE_VIEWS(TorchSmoke, TorchTask, SmokeParticles)
PARTICLE_VIEWS(LanternParticles, LanternTask, LanternParticles)
GLOW_VIEWS(CandleGlow, CandleTask)
GLOW_VIEWS(TorchGlow, TorchTask)
GLOW_VIEWS(LanternGlow, LanternTask)

void drawCandleCore(CandleTask *task, CandleCore *effect, int index)
{
    int count = 1, i;
    if (!effect->phase)
        return;
    EACH_VIEW(renderCandleCore(task, effect, i));
}

void drawTorchFire(TorchTask *task, TorchParticles *effect, int index)
{
    int count = 1, i;
    if ((task->flags & 0x100) && task->lightIds[index]) {
        Vec4 lightColor;
        float amount = effect->alpha[0] * (1.0f / 256.0f) + 0.64f;
        copyVector(&lightColor, &lights[task->lightIds[index]].color);
        scaleXYZInPlace(&lightColor, amount);
        setLightColor(task->lightIds[index], &lightColor);
    }
    EACH_VIEW(renderTorchFire(task, effect, i));
}

#undef GLOW_VIEWS
#undef PARTICLE_VIEWS
#undef EACH_VIEW
