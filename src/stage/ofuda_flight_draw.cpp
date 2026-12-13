#include "cut_quad.h"
#include "ofuda_flight.h"

extern int effectViewIndex;

void renderFlyingOfuda(FlyingOfuda *ofuda)
{
    ApiMatrix world, view;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint corners[4];
    int corner;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
#define SHEET ofuda->corners
#include "ofuda_corners.inl"
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = 0x80808080;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, view, center, corners, drawTextureQuad<InverseSourceAlpha>, 2, return);
}

void renderOfudaGlow(FlyingOfuda *effect, int screen)
{
    ApiMatrix world, view;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(effectViewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = FLOAT_COMPONENT(effect->position.x);
    world.rows[3].y = -effect->position.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->position.z);
    world.rows[3].w = 1;
    v[0].x = -20;
    v[0].y = -20;
    v[1].x = 20;
    v[1].y = -20;
    v[2].x = -20;
    v[2].y = 20;
    v[3].x = 20;
    v[3].y = 20;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    if (!effect->mode)
        v[0].color = 0x30101060;
    else if (effect->mode == 1)
        v[0].color = 0x30401010;
    else
        v[0].color = 0x30104010;
    v[1].color = v[2].color = v[3].color = v[0].color;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, view, center, v, drawTextureQuad<BlendOne>, 6, return);
}

void renderFlightSmoke(FlyingOfuda *ofuda, OfudaSmoke *smoke, int screen)
#include "ofuda_smoke_draw.inl"

void renderOfudaRing(FlyingOfuda *effect, OfudaRing *ring)
{
    ApiMatrix world, view;
    ApiVector4 center;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (int i = 0; i < 5; ++i) {
        center = ApiVector4(0, 0, 0, 1);
        TexturedPoint corners[4];
        int corner;
#define SHEET ring->corners[i]
#include "ofuda_corners.inl"
        corners[0].color = corners[1].color = corners[2].color = corners[3].color =
            (unsigned(ring->alpha) << 24) | 0x808080;
        QUEUE_EFFECT_QUAD(effectViewIndex, world, view, center, corners, drawTextureQuad<InverseSourceAlpha>, 2, continue);
    }
}

void renderRingSmoke(OfudaRing *ring, OfudaSmoke *smoke, int screen)
#define RING_SMOKE
#include "ofuda_smoke_draw.inl"
#undef RING_SMOKE
