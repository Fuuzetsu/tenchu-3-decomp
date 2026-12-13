#pragma once

#include "kekkai.h"
#include "effect_corner.h"
#include "effect_vertices.h"

#define SET_UV(left, top, right, bottom)                            \
    corners[0].u = corners[2].u = (left) / 256.0f;                   \
    corners[1].u = corners[3].u = (right) / 256.0f;                  \
    corners[0].v = corners[1].v = (top) / 256.0f;                    \
    corners[2].v = corners[3].v = (bottom) / 256.0f

#define TINT(value) \
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = (value)

#define SUBMIT_BARRIER_QUAD(slot)                                      \
    beginEffect(0);                                                    \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));         \
    appendEffectFloat(test.z);                                         \
    appendEffectWord(slot);                                            \
    appendEffectWord(WorldTextureFormat);                               \
    appendEffectWord(sizeof(TexturedPoint));                           \
    appendEffectMatrix(&world);                                        \
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX);                          \
    endEffect()

#define DRAW_BASE_TILE(slot)                                                                \
    for (i = 0; i < 4; ++i) {                                                               \
        CHECK_EFFECT_CORNER(i, world, 0);                                                   \
    }                                                                                       \
    test.x = (corners[0].x + corners[1].x + corners[2].x + corners[3].x) / 4;               \
    test.y = (corners[0].y + corners[1].y + corners[2].y + corners[3].y) / 4;               \
    test.z = (corners[0].z + corners[1].z + corners[2].z + corners[3].z) / 4;               \
    test.w = 1;                                                                             \
    apiTransform4(&test, &test, &world);                                                    \
    apiTransform4(&test, &test, &viewMatrix);                                               \
    clipped[4] = rejectEffect(0, test);                                                     \
    if (!clipped[0] || !clipped[1] || !clipped[2] || !clipped[3] || !clipped[4]) {          \
        SUBMIT_BARRIER_QUAD(slot);                                                          \
    }

#define ROTATED_BASE(angle, size, slot)                                                     \
    x = sine(angle) * (size) - cosine(angle) * (size);                                      \
    z = cosine(angle) * (size) + sine(angle) * (size);                                      \
    corners[0].x = FLOAT_COMPONENT(x);                                                      \
    corners[0].z = FLOAT_COMPONENT(z);                                                      \
    corners[1].x = -z;                                                                      \
    corners[1].z = FLOAT_COMPONENT(x);                                                      \
    corners[2].x = FLOAT_COMPONENT(z);                                                      \
    corners[2].z = -x;                                                                      \
    corners[3].x = -x;                                                                      \
    corners[3].z = -z;                                                                      \
    DRAW_BASE_TILE(slot)
