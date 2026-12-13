#pragma once

#include "cut_quad.h"

#define GLOW_SIZE(r) \
    corners[0].x = -r; \
    corners[0].y = -r; \
    corners[1].x = FLOAT_COMPONENT(r); \
    corners[1].y = -r; \
    corners[2].x = -r; \
    corners[2].y = FLOAT_COMPONENT(r); \
    corners[3].x = FLOAT_COMPONENT(r); \
    corners[3].y = FLOAT_COMPONENT(r)

#define GLOW_CENTER(p) \
    world.rows[3].x = FLOAT_COMPONENT(p.x); \
    world.rows[3].y = -p.y; \
    world.rows[3].z = FLOAT_COMPONENT(p.z)

#define GLOW_COLOR(value) \
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = value

#define DRAW_GLOW(view) \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    if (!rejectEffect(screen, point)) { \
        beginEffect(screen); \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
        appendEffectFloat(point.z); \
        appendEffectWord(6); \
        appendEffectWord(WorldTextureFormat); \
        appendEffectWord(sizeof(TexturedPoint)); \
        appendEffectMatrix(&world); \
        APPEND_QUAD(corners, APPEND_WORLD_VERTEX); \
        endEffect(); \
    }
