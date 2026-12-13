#pragma once

#include "effect_render.h"
#include "effect_vertices.h"

extern int effectViewIndex;

#define CHECK_BLOOD_CORNER(n, world, screen)                                 \
    test.x = FLOAT_COMPONENT(corners[n].x);                           \
    test.y = FLOAT_COMPONENT(corners[n].y);                           \
    test.z = FLOAT_COMPONENT(corners[n].z);                           \
    test.w = 1;                                                       \
    apiTransform4(&test, &test, &world);                              \
    apiTransform4(&test, &test, &viewMatrix);                         \
    clipped[n] = rejectEffect(screen, test)

// Reject only if all four corners fail. Sort on the last transformed Z.
#define SUBMIT_BLOOD_QUAD(world, regular)                             \
    CHECK_BLOOD_CORNER(0, world, effectViewIndex);                        \
    CHECK_BLOOD_CORNER(1, world, effectViewIndex);                        \
    CHECK_BLOOD_CORNER(2, world, effectViewIndex);                        \
    CHECK_BLOOD_CORNER(3, world, effectViewIndex);                        \
    if (clipped[0] && clipped[1] && clipped[2] && clipped[3])          \
        continue;                                                     \
    beginEffect(effectViewIndex);                                     \
    if (regular)                                                      \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)); \
    else                                                              \
        appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));         \
    appendEffectFloat(test.z);                                        \
    appendEffectWord(2);                                              \
    appendEffectWord(WorldTextureFormat);                             \
    appendEffectWord(sizeof(TexturedPoint));                           \
    appendEffectMatrix(&world);                                       \
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX);                         \
    endEffect()
