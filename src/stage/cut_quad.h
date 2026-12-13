#pragma once

#include "effect_render.h"
#include "effect_vertices.h"

#define SUBMIT_CUT_QUAD(world, view, point, v, blend, texture) \
    EMIT_CUT_QUAD(world, view, point, v, blend, texture, continue)

#define EMIT_CUT_QUAD(world, view, point, v, blend, texture, skip) \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    if (rejectEffect(0, point)) \
        skip; \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<blend>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(texture); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()
