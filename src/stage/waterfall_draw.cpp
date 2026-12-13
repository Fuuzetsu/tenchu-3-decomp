#include "cut_quad.h"
#include "mission_event.h"
#include "waterfall.h"

// Only the first half of each simulated pool is drawn.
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

void renderWaterfallMist(Waterfall *fall, WaterfallMist *mist, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 80.5f / 256;
    v[1].u = v[3].u = 143.5f / 256;
    for (int i = 0; i < 100; ++i) {
        if (!mist->phase[i])
            continue;
        if (!mist->timer[i])
            continue;
        if (eventCut >= 9 && mist->position[i].z < -6500)
            continue;
        if (eventCut >= 9 && mist->position[i].y < 13700)
            continue;
        if (eventCut == 2 && i % 2)
            continue;
        if (eventCut >= 9 && i % 2)
            continue;
        FALL_BILLBOARD(mist);
        FALL_SQUARE(mist);
        v[0].v = v[1].v = (i % 3 * 64 + 0.5f) / 256;
        v[2].v = v[3].v = v[0].v + 63.5f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(mist->alpha[i]) << 24) | 0x666678;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 235);
    }
}

void renderWaterfallHaze(Waterfall *fall, WaterfallHaze *haze, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 80.5f / 256;
    v[1].u = v[3].u = 143.5f / 256;
    for (int i = 0; i < 300; ++i) {
        if (!haze->phase[i])
            continue;
        if (!haze->timer[i])
            continue;
        if (eventCut >= 9 && haze->position[i].z < -6500)
            continue;
        if (eventCut >= 9 && haze->position[i].z > -4200)
            continue;
        if (eventCut >= 9 && haze->position[i].y < 13700)
            continue;
        if (eventCut == 2 && i % 2)
            continue;
        if (eventCut >= 9 && i % 2)
            continue;
        FALL_BILLBOARD(haze);
        float sineSize = sine(haze->angle[i]) * haze->size[i];
        float cosineSize = cosine(haze->angle[i]) * haze->size[i];
        v[0].x = -sineSize;
        v[0].y = -cosineSize;
        v[1].x = FLOAT_COMPONENT(cosineSize);
        v[1].y = -sineSize;
        v[2].x = -cosineSize;
        v[2].y = FLOAT_COMPONENT(sineSize);
        v[3].x = FLOAT_COMPONENT(sineSize);
        v[3].y = FLOAT_COMPONENT(cosineSize);
        v[0].v = v[1].v = (i % 3 * 64 + 0.5f) / 256;
        v[2].v = v[3].v = v[0].v + 63.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(haze->alpha[i]) << 24) | 0x646464;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 235);
    }
}

void renderWaterfallFoam(Waterfall *fall, WaterfallFoam *foam)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    for (int i = 0; i < 50; ++i) {
        if (!foam->phase[i])
            continue;
        if (!foam->timer[i])
            continue;
        if (eventCut >= 9 && foam->position[i].y > 15080)
            continue;
        FALL_BILLBOARD(foam);
        FALL_SQUARE(foam);
        v[0].u = v[2].u = (i % 4 * 32 + 0.5f) / 256;
        // Retail uses V as the base of the right-hand U coordinate.
        v[1].u = v[3].u = v[0].v + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(foam->alpha[i]) << 24) | 0x646464;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
    }
}

void renderStreamSpray(FallStream *fall, StreamSpray *spray, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 80.5f / 256;
    v[1].u = v[3].u = 143.5f / 256;
    for (int i = 0; i < 100; ++i) {
        if (!spray->phase[i])
            continue;
        if (!spray->timer[i])
            continue;
        if (eventCut == 2 && (i % 2 || spray->position[i].y > 1000))
            continue;
        if (eventCut >= 9 && spray->position[i].y < 13700)
            continue;
        point = ApiVector4(0, 0, 0, 1);
        FALL_BILLBOARD(spray);
        FALL_SQUARE(spray);
        v[0].v = v[1].v = (i % 3 * 64 + 0.5f) / 256;
        v[2].v = v[3].v = v[0].v + 63.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(spray->alpha[i] / 4) << 24) | 0x666678;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, InverseSourceAlpha, 235);
    }
}
