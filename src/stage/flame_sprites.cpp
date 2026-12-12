#include "effect_render.h"
#include "effect_vertices.h"
#include "flame_effects.h"
#include "view.h"

#define GLOW_CELL(x, y) \
    v[0].u = v[2].u = ((x) + 0.5f) / 256.0f; \
    v[1].u = v[3].u = ((x) + 31.5f) / 256.0f; \
    v[0].v = v[1].v = ((y) + 0.5f) / 256.0f; \
    v[2].v = v[3].v = ((y) + 31.5f) / 256.0f

#define X_EXTENT(r) \
    v[0].x = -r; \
    v[1].x = FLOAT_COMPONENT(r); \
    v[2].x = -r; \
    v[3].x = FLOAT_COMPONENT(r)
#define Y_EXTENT(r) \
    v[0].y = -r; \
    v[1].y = -r; \
    v[2].y = FLOAT_COMPONENT(r); \
    v[3].y = FLOAT_COMPONENT(r)

#define SUBMIT_GLOW(texture) \
    apiTransform4(&center, &center, &world); \
    apiTransform4(&center, &center, &view); \
    if (rejectEffect(viewIndex, center)) \
        return; \
    beginEffect(viewIndex); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    appendEffectFloat(center.z); \
    appendEffectWord(texture); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderCandleCore(CandleTask *task, CandleCore *effect, int viewIndex)
{
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    world.rows[3].x = FLOAT_COMPONENT(effect->position.x);
    world.rows[3].y = -effect->position.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->position.z);
    X_EXTENT(effect->size);
    v[0].y = 0.0f;
    v[1].y = 0.0f;
    v[2].y = effect->size * 2.0f;
    v[3].y = effect->size * 2.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;

    // Retail calculates an animated 16-pixel cell but immediately
    // replaces its coordinates with the fixed glow used by both layers.
    v[0].u = v[2].u = ((effect->frame % 2) * 16 + 128.5f) / 256.0f;
    v[1].u = v[3].u = v[0].u + 15.0f / 256.0f;
    v[0].v = v[1].v = ((effect->frame / 2) * 16 + 64.5f) / 256.0f;
    v[2].v = v[3].v = v[0].v + 15.0f / 256.0f;
    GLOW_CELL(160, 96);
    if (task->flags & 32)
        v[0].color = 0x80202060;
    else
        v[0].color = 0x80804010;
    v[1].color = v[2].color = v[3].color = v[0].color;
    SUBMIT_GLOW(2);

    center = ApiVector4(0, 0, 0, 1);
    world.rows[3].x = FLOAT_COMPONENT(effect->position.x);
    world.rows[3].y = -effect->position.y + effect->size * 0.5f;
    world.rows[3].z = FLOAT_COMPONENT(effect->position.z);
    X_EXTENT(effect->size);
    Y_EXTENT(effect->size);
    GLOW_CELL(160, 96);
    if (task->flags & 32)
        v[0].color = 0x40202060;
    else
        v[0].color = 0x40804010;
    v[1].color = v[2].color = v[3].color = v[0].color;
    SUBMIT_GLOW(2);
}

#define CANDLE
void renderCandleGlow(CandleTask *task, FlameGlow *effect, int index, int viewIndex)
#include "flame_halo.inl"

void renderTorchGlow(TorchTask *task, FlameGlow *effect, int index, int viewIndex)
#include "flame_halo.inl"

#define LANTERN
void renderLanternGlow(LanternTask *task, FlameGlow *effect, int index, int viewIndex)
#include "flame_halo.inl"
