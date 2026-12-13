#include "life_effects.h"
#include "wind.h"

#define MOVE_LIFE_PARTICLE(windFactor) \
    if (stageWind) { \
        scaleXYZ(&offset, &stageWind->velocity, windFactor); \
        addVector(&layer->position[i], &layer->position[i], &offset); \
    } \
    addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]); \
    layer->angle[i] = wrapAngle(layer->angle[i] + layer->spin[i]); \
    if (!(layer->timer[i] % 6)) \
        ++layer->tile[i]; \
    if (layer->tile[i] > 3) \
        layer->tile[i] = 0

#define STOP_SPEED 4.0f
#define BURST_SIZE 6.0f
#define STEADY_SIZE 4.0f
#define START_DRAG 0.6f
#define WIND_SCALE 0.1f
#define START_SHRINK 0.4f
#define STEADY_SHRINK 0.08f
void stepLifeParticles(LifeEffect *effect, LifeParticles *layer)
#include "life_particles.inl"

#define MYSTIC
#define STOP_SPEED 3.0f
#define BURST_SIZE 30.0f
#define STEADY_SIZE 24.0f
#define START_DRAG 0.8f
#define WIND_SCALE 0.5f
#define START_SHRINK 1.5f
#define STEADY_SHRINK 0.8f
void stepMysticParticles(LifeEffect *effect, LifeParticles *layer)
#include "life_particles.inl"
#undef MYSTIC

void stepLifeSmoke(LifeEffect *effect, LifeSmoke *layer)
{
    int i;
    Vec4 offset;
    for (i = 0; i < 20; ++i) {
        switch (layer->phase[i]) {
        case 0:
            if (effect->mode == LifeStarting && effect->life > 20) {
                offset.x = (-0.5f + randomUnit()) * 0.5f;
                offset.y = (-0.9f + randomUnit()) * 2;
                offset.z = (-0.5f + randomUnit()) * 0.5f;
                offset.w = 0;
            } else {
                offset.x = (-0.5f + randomUnit()) * 0.5f;
                offset.y = (-0.9f + randomUnit()) * 3;
                offset.z = (-0.5f + randomUnit()) * 0.5f;
                offset.w = 0;
            }
            addVector(&layer->position[i], &effect->origin, &offset);
            scaleXYZ(&layer->velocity[i], &offset, 0.5f);
            layer->angle[i] = (-0.5f + randomUnit()) * 6.2831855f;
            layer->spin[i] = (-0.5f + randomUnit()) * 0.1f;
            layer->size[i] = 1;
            layer->tile[i] = randomBelow(4);
            layer->alpha[i] = 0;
            layer->timer[i] = randomBelow(30);
            ++layer->phase[i];
            break;
        case 1:
            scaleXYZ(&layer->velocity[i], &layer->velocity[i], 0.9f);
            layer->velocity[i].y -= 0.03f;
            MOVE_LIFE_PARTICLE(0.1f);
            layer->size[i] += 0.4f;
            layer->alpha[i] = (unsigned char)(layer->timer[i] * 2);
            if (effect->mode != LifeStarting)
                layer->alpha[i] = 0;
            if (layer->timer[i])
                --layer->timer[i];
            else if (effect->mode == LifeStarting && effect->life > 20)
                layer->phase[i] = 0;
            break;
        }
    }
}
