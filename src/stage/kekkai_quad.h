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
