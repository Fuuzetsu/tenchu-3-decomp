#pragma once

#define FALL_BILLBOARD(pool) \
    world.rows[3].x = FLOAT_COMPONENT(pool->position[i].x); \
    world.rows[3].y = -pool->position[i].y; \
    world.rows[3].z = FLOAT_COMPONENT(pool->position[i].z)

#define FALL_SQUARE(pool) \
    v[0].x = -pool->size[i]; \
    v[0].y = -pool->size[i]; \
    v[1].x = FLOAT_COMPONENT(pool->size[i]); \
    v[1].y = -pool->size[i]; \
    v[2].x = -pool->size[i]; \
    v[2].y = FLOAT_COMPONENT(pool->size[i]); \
    v[3].x = FLOAT_COMPONENT(pool->size[i]); \
    v[3].y = FLOAT_COMPONENT(pool->size[i])
