#include "cut_quad.h"
#include "screen.h"
#include "water_pillar.h"

void createStage26FootSplash(const Vec4 *position)
{
    Stage26FootSplash *current = (Stage26FootSplash *)createTask(
        updateStage26FootSplash, 23000, sizeof(Stage26FootSplash), "St26FootWaterSplash");
    current->alternate = drawStage26FootSplash;
    current->group = 17;
    copyVector(&current->position, position);
    current->life = 20;
    current->position.x += randomBelow(40) + -20.0f;
    current->position.z += randomBelow(40) + -20.0f;
    current->velocity.x = 0;
    current->velocity.y = -randomBelow(20) * 0.1f;
    current->velocity.z = randomBelow(30) * 0.1f;
    current->velocity.w = 1;
    copyVector(&current->surface, position);
    current->ringLife = 20;
    current->surface.x += randomBelow(40) + -20.0f;
    current->surface.z += randomBelow(40) + -20.0f;
    current->drift = randomBelow(30) * 0.1f;
}

void updateStage26FootSplash(void *data)
{
    Stage26FootSplash *current = (Stage26FootSplash *)data;
    if (current->life) {
        --current->life;
        addVector(&current->position, &current->position, &current->velocity);
    }
    if (current->ringLife) {
        --current->ringLife;
        current->surface.z += current->drift;
    }
    drawStage26FootSplash(data);
}

void drawStage26FootSplash(void *data)
{
    Stage26FootSplash *current = (Stage26FootSplash *)data;
    if ((stageSignals & EndStage) || (!current->life && !current->ringLife)) {
        destroyTask(current);
        return;
    }
    if (!(gameFlags & SplitScreen))
        renderStage26FootSplash(current, 0);
    else {
        renderStage26FootSplash(current, 1);
        renderStage26FootSplash(current, 2);
    }
}

#define SUBMIT_SPLASH() \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    if (!rejectEffect(0, point)) { \
        beginEffect(0); \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
        appendEffectFloat(point.z); \
        appendEffectWord(4); \
        appendEffectWord(WorldTextureFormat); \
        appendEffectWord(sizeof(TexturedPoint)); \
        appendEffectMatrix(&world); \
        APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
        endEffect(); \
    }

void renderStage26FootSplash(Stage26FootSplash *effect, int screen)
{
    ApiMatrix view, world;
    // Retail transforms this point without assigning an initial value.
    // The horizontal pass reuses the result of the billboard pass.
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    if (effect->life) {
        world.rows[3].x = FLOAT_COMPONENT(effect->position.x);
        world.rows[3].y = -effect->position.y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position.z);
        float size = (20 - effect->life) * 2.0f + 20;
        v[0].x = -size;
        v[0].y = -size;
        v[1].x = FLOAT_COMPONENT(size);
        v[1].y = -size;
        v[2].x = -size;
        v[2].y = FLOAT_COMPONENT(size);
        v[3].x = FLOAT_COMPONENT(size);
        v[3].y = FLOAT_COMPONENT(size);
        v[0].z = v[1].z = v[2].z = v[3].z = 0;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned((unsigned char)(effect->life * 1.5f)) << 24) | 0x7d5a64;
        SUBMIT_SPLASH();
    }
    apiIdentity(&world);
    if (effect->life) {
        float size = (20 - effect->ringLife) * 2.0f + 50;
        world.rows[3].x = FLOAT_COMPONENT(effect->surface.x);
        world.rows[3].y = -effect->surface.y;
        world.rows[3].z = FLOAT_COMPONENT(effect->surface.z);
        v[0].x = -size;
        v[1].x = FLOAT_COMPONENT(size);
        v[2].x = -size;
        v[3].x = FLOAT_COMPONENT(size);
        v[0].y = v[1].y = v[2].y = v[3].y = 0;
        v[0].z = -size;
        v[1].z = -size;
        v[2].z = FLOAT_COMPONENT(size);
        v[3].z = FLOAT_COMPONENT(size);
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(effect->ringLife) << 24) | 0x7d5a64;
        SUBMIT_SPLASH();
    }
}
