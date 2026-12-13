#pragma once

#include "effect_render.h"

#define CHECK_EFFECT_CORNER(n, world, screen)                                 \
    test.x = FLOAT_COMPONENT(corners[n].x);                           \
    test.y = FLOAT_COMPONENT(corners[n].y);                           \
    test.z = FLOAT_COMPONENT(corners[n].z);                           \
    test.w = 1;                                                       \
    apiTransform4(&test, &test, &world);                              \
    apiTransform4(&test, &test, &viewMatrix);                         \
    clipped[n] = rejectEffect(screen, test)
