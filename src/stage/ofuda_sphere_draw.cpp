#include "cut_quad.h"
#include "ofuda_flight.h"

#define GLOW_UV() \
    corners[0].u = corners[2].u = 224.5f / 256; \
    corners[1].u = corners[3].u = 255.5f / 256; \
    corners[0].v = corners[1].v = 64.5f / 256; \
    corners[2].v = corners[3].v = 95.5f / 256

#define GLOW_SIZE(r) \
    corners[0].x = -r; \
    corners[0].y = -r; \
    corners[1].x = FLOAT_COMPONENT(r); \
    corners[1].y = -r; \
    corners[2].x = -r; \
    corners[2].y = FLOAT_COMPONENT(r); \
    corners[3].x = FLOAT_COMPONENT(r); \
    corners[3].y = FLOAT_COMPONENT(r)

#define GLOW_CENTER(p) \
    world.rows[3].x = FLOAT_COMPONENT(p.x); \
    world.rows[3].y = -p.y; \
    world.rows[3].z = FLOAT_COMPONENT(p.z)

#define GLOW_COLOR(value) \
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = value

#define DRAW_GLOW() \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    if (!rejectEffect(screen, point)) { \
        beginEffect(screen); \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
        appendEffectFloat(point.z); \
        appendEffectWord(6); \
        appendEffectWord(WorldTextureFormat); \
        appendEffectWord(sizeof(TexturedPoint)); \
        appendEffectMatrix(&world); \
        APPEND_QUAD(corners, APPEND_WORLD_VERTEX); \
        endEffect(); \
    }

void renderOfudaSphere(OfudaSphere *effect, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint corners[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    GLOW_UV();
    GLOW_COLOR((unsigned(effect->age >> 1) << 24) | 0x082680);
    for (i = 0; i < 3; ++i) {
        point = ApiVector4(0, 0, 0, 1);
        GLOW_CENTER(effect->slices[i]);
        GLOW_SIZE(effect->sliceRadius[i]);
        QUEUE_EFFECT_QUAD(screen, world, view, point, corners, drawTextureQuad<BlendOne>, 6, continue);
    }
    point = ApiVector4(0, 0, 0, 1);
    GLOW_CENTER(effect->center);
    GLOW_SIZE(effect->radius);
    DRAW_GLOW();
    point = ApiVector4(0, 0, 0, 1);
    corners[0].x = -effect->radius * 0.3f;
    corners[0].y = -effect->radius * 0.3f;
    corners[1].x = effect->radius * 0.3f;
    corners[1].y = -effect->radius * 0.3f;
    corners[2].x = -effect->radius * 0.3f;
    corners[2].y = effect->radius * 0.3f;
    corners[3].x = effect->radius * 0.3f;
    corners[3].y = effect->radius * 0.3f;
    GLOW_COLOR((unsigned(effect->age * 2) << 24) | 0x788a80);
    DRAW_GLOW();
    point = ApiVector4(0, 0, 0, 1);
    GLOW_SIZE(effect->glowRadius);
    corners[0].u = corners[2].u = 128.5f / 256;
    corners[1].u = corners[3].u = 159.5f / 256;
    corners[0].v = corners[1].v = 32.5f / 256;
    corners[2].v = corners[3].v = 63.5f / 256;
    GLOW_COLOR((unsigned(effect->age * 4) << 24) | 0x082680);
    DRAW_GLOW();
}

void renderOfudaArcs(OfudaSphere *effect, OfudaArcs *bolt, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint corners[4];
    int arc, j;
    effectView(screen, &camera);
    apiIdentity(&world);
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    corners[0].v = corners[1].v = 144.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (arc = 0; arc < 4; ++arc) {
        for (j = 0; j < 9; ++j) {
            test = ApiVector4(bolt->point[arc][j].x, bolt->point[arc][j].y, bolt->point[arc][j].z, 1);
#include "arc_segment.inl"
            unsigned char fade[2];
            if (!bolt->delay[arc]) {
                fade[0] = (unsigned char)((10 - j) * 10);
                fade[1] = (unsigned char)((10 - j - 1) * 10);
            } else {
                fade[0] = (unsigned char)(bolt->delay[arc] * 5);
                fade[1] = (unsigned char)(bolt->delay[arc] * 5);
            }
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | 0x788a80;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | 0x788a80;
            QUEUE_EFFECT_QUAD(screen, world, camera, test, corners, drawTextureQuad<BlendOne>, 6, continue);
        }
    }
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    GLOW_SIZE(10.0f);
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    GLOW_UV();
    GLOW_COLOR(0x04788a80);
    for (arc = 0; arc < 4; ++arc) {
        for (j = 0; j < 10; ++j) {
            test = ApiVector4(0, 0, 0, 1);
            GLOW_CENTER(bolt->point[arc][j]);
            QUEUE_EFFECT_QUAD(screen, world, camera, test, corners, drawTextureQuad<BlendOne>, 6, continue);
        }
    }
}
