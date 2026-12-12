#include "flame_effects.h"

void updateCandleCore(CandleTask *task, CandleCore *effect, int index)
{
    switch (effect->phase) {
    case 0:
        effect->size = randomUnit() * 2.0f + 2.0f;
        effect->frame = (short)randomBelow(4);
        effect->delay = (short)randomBelow(4);
        ++effect->phase;
    case 1:
        copyVector(&effect->position, &task->positions[index]);
        if (!effect->delay)
            effect->frame = (short)((effect->frame + 1) & 3);
        if (effect->delay)
            --effect->delay;
        else
            effect->delay = (short)(randomBelow(3) + 1);
    }
}

// The initialization tick also takes the first step of a bounded
// random walk. The glow uses the intensity from before that step.
#define INIT_GLOW(size) \
    effect->radius = size; \
    effect->alpha = 0; \
    effect->intensity = (short)randomBelow(10); \
    ++effect->phase
#define STEP_GLOW() \
    if (randomBelow(2)) { \
        if (effect->intensity < 9) \
            ++effect->intensity; \
    } else { \
        if (effect->intensity > 0) \
            --effect->intensity; \
    }

void updateCandleGlow(CandleTask *task, FlameGlow *effect, int index)
{
    switch (effect->phase) {
    case 0:
        INIT_GLOW(24.0f);
    case 1:
        effect->alpha = (unsigned char)(effect->intensity + 10);
        STEP_GLOW()
    }
}

void updateTorchGlow(TorchTask *task, FlameGlow *effect, int index)
{
    switch (effect->phase) {
    case 0:
        INIT_GLOW(50.0f);
    case 1:
        effect->alpha = (unsigned char)(effect->intensity + 20);
        STEP_GLOW()
    }
}

void updateLanternGlow(LanternTask *task, FlameGlow *effect, int index)
{
    switch (effect->phase) {
    case 0:
        INIT_GLOW(80.0f);
    case 1:
        if (task->flags & 64)
            effect->alpha = (unsigned char)(effect->intensity + 15);
        else if (task->flags & 32)
            effect->alpha = (unsigned char)(effect->intensity + 20);
        else
            effect->alpha = (unsigned char)(effect->intensity + 10);
        STEP_GLOW()
    }
}

#undef STEP_GLOW
#undef INIT_GLOW

#define ORBIT() \
    copyVector(&effect->position[i], &task->positions[index]); \
    effect->position[i].y += effect->height[i]; \
    effect->position[i].x += sine(effect->angle[i]) * effect->radius[i]; \
    effect->position[i].z += cosine(effect->angle[i]) * effect->radius[i]

void updateLanternParticles(LanternTask *task, LanternParticles *effect, int index)
{
    for (int i = 0; i < 16; ++i) {
        switch (effect->phase[i]) {
        case 0:
            effect->radius[i] = randomUnit() * 20.0f + 20.0f;
            effect->height[i] = (randomUnit() + (-0.5f)) * 70.0f;
            effect->angle[i] = wrapAngle((randomUnit() + (-0.5f)) * 6.2831855f);
            effect->speed[i] = wrapAngle((randomUnit() + (-0.5f)) * 0.05f);
            ORBIT();
            effect->frame[i] = (short)randomBelow(4);
            effect->size[i] = randomUnit() * 20.0f + 30.0f;
            effect->alpha[i] = 0;
            effect->life[i] = (short)randomBelow(40);
            ++effect->phase[i];
            break;
        case 1:
            effect->angle[i] = wrapAngle(effect->angle[i] + effect->speed[i]);
            ORBIT();
            if (effect->alpha[i] < effect->life[i])
                ++effect->alpha[i];
            else
                effect->alpha[i] = (unsigned char)effect->life[i];
            if (effect->life[i])
                --effect->life[i];
            else
                effect->phase[i] = 0;
            break;
        }
    }
}
#undef ORBIT
