#pragma once

#include "effect_render.h"
#include "effect_vertices.h"

#define SUBMIT_CUT_QUAD(world, view, point, v, blend, texture) \
    EMIT_CUT_QUAD(world, view, point, v, blend, texture, continue)

#define EMIT_CUT_QUAD(world, view, point, v, blend, texture, skip) \
    QUEUE_EFFECT_QUAD(0, world, view, point, v, drawTextureQuad<blend>, texture, skip)

#define QUEUE_EFFECT_QUAD(screen, world, view, point, v, callback, texture, skip) \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    if (rejectEffect(screen, point)) \
        skip; \
    beginEffect(screen); \
    appendEffectWord(EFFECT_ADDRESS(callback)); \
    appendEffectFloat(point.z); \
    appendEffectWord(texture); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()
