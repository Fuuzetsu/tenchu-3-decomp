#pragma once

#define FALL_BILLBOARD(pool) \
    world.rows[3].x = FLOAT_COMPONENT(pool->position[i].x); \
    world.rows[3].y = -pool->position[i].y; \
    world.rows[3].z = FLOAT_COMPONENT(pool->position[i].z)

#define FALL_SQUARE(pool) WATER_SQUARE(pool->size[i])

#define WATER_SQUARE(radius) \
    v[0].x = -radius; \
    v[0].y = -radius; \
    v[1].x = FLOAT_COMPONENT(radius); \
    v[1].y = -radius; \
    v[2].x = -radius; \
    v[2].y = FLOAT_COMPONENT(radius); \
    v[3].x = FLOAT_COMPONENT(radius); \
    v[3].y = FLOAT_COMPONENT(radius)

#define WATER_SURFACE(radius) \
    v[0].x = -radius; \
    v[1].x = FLOAT_COMPONENT(radius); \
    v[2].x = -radius; \
    v[3].x = FLOAT_COMPONENT(radius); \
    v[0].y = v[1].y = v[2].y = v[3].y = 0; \
    v[0].z = -radius; \
    v[1].z = -radius; \
    v[2].z = FLOAT_COMPONENT(radius); \
    v[3].z = FLOAT_COMPONENT(radius)
