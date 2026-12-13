#include "kekkai_quad.h"

#define DRAW_BASE_TILE(slot)                                                               \
    for (i = 0; i < 4; ++i) {                                                              \
        CHECK_EFFECT_CORNER(i, world, 0);                                                   \
    }                                                                                      \
    test.x = (corners[0].x + corners[1].x + corners[2].x + corners[3].x) / 4;               \
    test.y = (corners[0].y + corners[1].y + corners[2].y + corners[3].y) / 4;               \
    test.z = (corners[0].z + corners[1].z + corners[2].z + corners[3].z) / 4;               \
    test.w = 1;                                                                            \
    apiTransform4(&test, &test, &world);                                                    \
    apiTransform4(&test, &test, &viewMatrix);                                               \
    clipped[4] = rejectEffect(0, test);                                                     \
    if (!clipped[0] || !clipped[1] || !clipped[2] || !clipped[3] || !clipped[4]) {          \
        SUBMIT_BARRIER_QUAD(slot);                                                          \
    }

#define CORE_SIZE (extent / 128.0f * 56.0f)
#define BASE_QUARTER(edgeX, edgeZ)              \
    corners[0].x = corners[2].x = edgeX;        \
    corners[1].x = corners[3].x = 0;            \
    corners[0].z = corners[1].z = edgeZ;        \
    corners[2].z = corners[3].z = 0;            \
    DRAW_BASE_TILE(2)

#define ROTATED_BASE(angle)                                                \
    x = sine(angle) * CORE_SIZE - cosine(angle) * CORE_SIZE;                \
    z = cosine(angle) * CORE_SIZE + sine(angle) * CORE_SIZE;                \
    corners[0].x = FLOAT_COMPONENT(x);                                      \
    corners[0].z = FLOAT_COMPONENT(z);                                      \
    corners[1].x = -z;                                                     \
    corners[1].z = FLOAT_COMPONENT(x);                                      \
    corners[2].x = FLOAT_COMPONENT(z);                                      \
    corners[2].z = -x;                                                     \
    corners[3].x = -x;                                                     \
    corners[3].z = -z;                                                     \
    DRAW_BASE_TILE(8)

void drawKekkaiBase(Kekkai *effect)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    float extent, x, z;
    TexturedPoint corners[4];
    int i, clipped[5];
    effectView(0, &viewMatrix);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
    world.rows[3].y = -(effect->center.y + -25.0f);
    world.rows[3].z = FLOAT_COMPONENT(effect->center.z);
    extent = effect->radius * 2.0f * 128.0f / 112.0f;
    corners[0].x = corners[2].x = -extent;
    corners[1].x = corners[3].x = FLOAT_COMPONENT(extent);
    corners[0].y = corners[1].y = corners[2].y = corners[3].y = 0;
    corners[0].z = corners[1].z = FLOAT_COMPONENT(extent);
    corners[2].z = corners[3].z = -extent;
    SET_UV(225.5f, 65.5f, 255.5f, 95.5f);
    TINT((unsigned(effect->alpha) << 24) | 0x402000);
    DRAW_BASE_TILE(6);

    SET_UV(96.5f, 64.5f, 127.5f, 95.5f);
    TINT((unsigned(effect->alpha) << 24) | 0xff8000);
    BASE_QUARTER(-CORE_SIZE, -CORE_SIZE);
    BASE_QUARTER(CORE_SIZE, -CORE_SIZE);
    BASE_QUARTER(-CORE_SIZE, CORE_SIZE);
    BASE_QUARTER(CORE_SIZE, CORE_SIZE);

    SET_UV(0.5f, 128.5f, 111.5f, 239.5f);
    TINT((effect->color & 0xff000000) | ((effect->color & 0xff0000) >> 16) |
         (effect->color & 0xff00) | ((effect->color & 0xff) << 16));
    ROTATED_BASE(effect->innerAngle);
    ROTATED_BASE(effect->outerAngle);
}

#define DRAW_RING_TILE(slot)                                                \
    TINT((unsigned(effect->brightness[i]) << 24) | 0x402000);                \
    for (j = 0; j < 4; ++j) {                                               \
        CHECK_EFFECT_CORNER(j, world, 0);                                    \
    }                                                                       \
    if (clipped[0] && clipped[1] && clipped[2] && clipped[3])                \
        continue;                                                           \
    SUBMIT_BARRIER_QUAD(slot)

void drawKekkaiRing(Kekkai *effect, int distant)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint corners[4];
    int i, j, clipped[4];
    effectView(0, &viewMatrix);
    apiIdentity(&world);
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    for (i = 0; i < 16; ++i) {
        if (effect->brightness[i]) {
            apiRotateY(&world, effect->angle[i]);
            world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
            world.rows[3].y = -effect->position[i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
            corners[0].x = -16;
            corners[1].x = 16;
            corners[2].x = -16;
            corners[3].x = 16;
            corners[0].y = corners[1].y = FLOAT_COMPONENT(effect->height[i]);
            corners[2].y = corners[3].y = 0;
            SET_UV(192.5f, 64.5f, 223.5f, 127.5f);
            DRAW_RING_TILE(2);
        }
    }
    if (!distant) {
        apiInverse(&world, 0, &viewMatrix);
        world.rows[3].w = 1;
        for (i = 0; i < 16; ++i) {
            if (effect->brightness[i]) {
                world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
                world.rows[3].y = -(effect->position[i].y - 10.0f);
                world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
                corners[0].x = -20;
                corners[0].y = -20;
                corners[1].x = 20;
                corners[1].y = -20;
                corners[2].x = -20;
                corners[2].y = 20;
                corners[3].x = 20;
                corners[3].y = 20;
                SET_UV(224.5f, 64.5f, 255.5f, 95.5f);
                DRAW_RING_TILE(6);
            }
        }
    }
}
