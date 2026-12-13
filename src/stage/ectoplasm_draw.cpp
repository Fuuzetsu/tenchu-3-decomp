#include "cut_quad.h"
#include "ectoplasm.h"
#include "screen.h"

void drawEctoplasmGlow(Ectoplasm *effect, EctoplasmGlow *glow)
{
    int count = 1, i;
    if (!glow->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderEctoplasmGlow(effect, glow, i);
}

void renderEctoplasmGlow(Ectoplasm *effect, EctoplasmGlow *glow, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    TexturedPoint v[4];
    // Even the second submission uses the first view and samples fresh jitter.
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = (randomUnit() + -0.5f) * 5 + effect->center.x;
    world.rows[3].y = -((randomUnit() + -0.5f) * 5 + effect->center.y);
    world.rows[3].z = (randomUnit() + -0.5f) * 5 + effect->center.z;
    world.rows[3].w = 1;
    v[0].x = -glow->radius;
    v[0].y = -glow->radius;
    v[1].x = FLOAT_COMPONENT(glow->radius);
    v[1].y = -glow->radius;
    v[2].x = -glow->radius;
    v[2].y = FLOAT_COMPONENT(glow->radius);
    v[3].x = FLOAT_COMPONENT(glow->radius);
    v[3].y = FLOAT_COMPONENT(glow->radius);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(glow->alpha) << 24) | 0x800000;
    EMIT_CUT_QUAD(world, view, point, v, BlendOne, 6, return);
}

void drawEctoplasmOrbit(Ectoplasm *effect, EctoplasmOrbit *layer)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderEctoplasmOrbit(effect, layer, i);
}

void renderEctoplasmOrbit(Ectoplasm *effect, EctoplasmOrbit *layer, int screen)
#include "ectoplasm_layer.inl"

void drawEctoplasmMist(Ectoplasm *effect, EctoplasmMist *layer)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderEctoplasmMist(effect, layer, i);
}

#define ROTATING_MIST
void renderEctoplasmMist(Ectoplasm *effect, EctoplasmMist *layer, int screen)
#include "ectoplasm_layer.inl"
