#pragma once

#define BILLBOARD_SQUARE(radius) \
    v[0].x = -radius; \
    v[0].y = -radius; \
    v[1].x = FLOAT_COMPONENT(radius); \
    v[1].y = -radius; \
    v[2].x = -radius; \
    v[2].y = FLOAT_COMPONENT(radius); \
    v[3].x = FLOAT_COMPONENT(radius); \
    v[3].y = FLOAT_COMPONENT(radius)
