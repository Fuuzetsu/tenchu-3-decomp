#include "cut_quad.h"
#include "mission_event.h"
#include "water_billboard.h"
#include "water_pillar.h"

#define WATER_TILES(pool) \
    v[0].u = v[2].u = (pool->tile[i] * 48 + 64 + 0.5f) / 256; \
    v[1].u = v[3].u = v[0].u + 47.0f / 256

#define WATER_COLOR(pool) \
    float alpha = pool->alpha[i] * 2.0f; \
    if (alpha > 255) \
        alpha = 255; \
    v[0].color = v[1].color = v[2].color = v[3].color = \
        (unsigned((unsigned char)alpha) << 24) | 0x666678

#define WATER_CENTER() \
    point.x = (v[0].x + v[1].x + v[2].x + v[3].x) / 4; \
    point.y = (v[0].y + v[1].y + v[2].y + v[3].y) / 4; \
    point.z = (v[0].z + v[1].z + v[2].z + v[3].z) / 4; \
    point.w = 1

void renderWaterfallSpray(WaterfallSpray *effect)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    for (int i = 0; i < 50; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        if (eventCut == 2 && i % 2)
            continue;
        FALL_BILLBOARD(effect);
        FALL_SQUARE(effect);
        if (effect->tile[i] <= 3) {
            WATER_TILES(effect);
            v[0].v = v[1].v = 160.5f / 256;
            v[2].v = v[3].v = 207.5f / 256;
        } else {
            v[0].u = v[2].u = 0.5f / 256;
            v[1].u = v[3].u = 63.5f / 256;
            v[0].v = v[1].v = 128.5f / 256;
            v[2].v = v[3].v = 191.5f / 256;
        }
        WATER_COLOR(effect);
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
    }
}

void renderPillarJets(WaterPillar *pillar, PillarJets *jets)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = 0;
    world.rows[3].y = 0;
    world.rows[3].z = 0;
    world.rows[3].w = 1;
    v[0].u = v[2].u = 80.5f / 256;
    v[1].u = v[3].u = 143.5f / 256;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 63.5f / 256;
    for (int i = 0; i < 32; ++i) {
        if (!jets->phase[i])
            continue;
        if (!jets->timer[i])
            continue;
        point.x = (jets->position[i].x + jets->base[i].x) / 2;
        point.y = -(jets->position[i].y + jets->base[i].y) / 2;
        point.z = (jets->position[i].z + jets->base[i].z) / 2;
        world.rows[3].x = FLOAT_COMPONENT(point.x);
        world.rows[3].y = FLOAT_COMPONENT(point.y);
        world.rows[3].z = FLOAT_COMPONENT(point.z);
        v[0].x = -jets->size[i] + (jets->position[i].x - point.x);
        v[0].y = -jets->size[i] + (-jets->position[i].y - point.y) * 2;
        v[1].x = (jets->position[i].x - point.x) + jets->size[i];
        v[1].y = -jets->size[i] + (-jets->position[i].y - point.y) * 2;
        v[2].x = -jets->size[i] + (jets->base[i].x - point.x);
        v[2].y = (-jets->base[i].y - point.y) * 2 + jets->size[i];
        v[3].x = (jets->base[i].x - point.x) + jets->size[i];
        v[3].y = (-jets->base[i].y - point.y) * 2 + jets->size[i];
        v[0].z = v[1].z = jets->position[i].z - point.z;
        v[2].z = v[3].z = jets->base[i].z - point.z;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(jets->alpha[i]) << 24) | 0x808080;
        WATER_CENTER();
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 235);
    }
}

void renderPillarSpray(WaterPillar *pillar, PillarSpray *spray)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 207.5f / 256;
    for (int i = 0; i < 32; ++i) {
        if (!spray->phase[i])
            continue;
        if (!spray->timer[i])
            continue;
        FALL_BILLBOARD(spray);
        FALL_SQUARE(spray);
        WATER_TILES(spray);
        v[0].color = v[1].color = v[2].color = v[3].color =
            ((unsigned(spray->alpha[i]) << 1) << 24) | 0x808080;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
    }
}

void renderPillarRings(PillarRings *effect)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].u = v[2].u = 64.5f / 256;
    v[1].u = v[3].u = 127.5f / 256;
    v[0].v = v[1].v = 32.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    for (int i = 0; i < 3; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        for (int j = 0; j < 4; ++j) {
#define POOL_Y(y) -y
#include "pool_quadrant.inl"
            WATER_COLOR(effect);
            WATER_CENTER();
            SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
        }
    }
}
