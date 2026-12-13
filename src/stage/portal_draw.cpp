#include "effect_render.h"
#include "effect_vertices.h"
#include "portal.h"

// The glow pass reuses the transformed test point as the next
// billboard's origin, so the projected offsets depend on draw order.
#define CLIP_PORTAL_FACE(v) \
    test.x = (v[0].x + v[1].x + v[2].x + v[3].x) / 4; \
    test.y = (v[0].y + v[1].y + v[2].y + v[3].y) / 4; \
    test.z = (v[0].z + v[1].z + v[2].z + v[3].z) / 4; \
    test.w = 1; \
    apiTransform4(&test, &test, &world); \
    apiTransform4(&test, &test, &camera); \
    if (rejectEffect(0, test)) \
        continue

void renderPortalLines(Portal *portal, PortalTrails *bolt)
{
    ApiMatrix projection, camera, world;
    ApiVector4 test;
    TexturedPoint corners[4];
    effectView(0, &camera);
    apiIdentity(&world);
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    corners[0].v = corners[1].v = 144.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (int arc = 0; arc < 4; ++arc) {
        if (!bolt->phase[arc])
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        appendEffectFloat(0);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        int count = 0;
        for (int j = 0; j < 17; ++j) {
#include "arc_horizontal.inl"
            CLIP_PORTAL_FACE(corners);
            unsigned char fade[2];
            fade[0] = (unsigned char)((18 - j) * 20);
            fade[1] = (unsigned char)((18 - j - 1) * 20);
            corners[0].color = corners[1].color = ((unsigned(fade[0]) << 1) << 24) | 0x301400;
            corners[2].color = corners[3].color = ((unsigned(fade[1]) << 1) << 24) | 0x301400;
            APPEND_WORLD_VERTEX(corners[0]);
            APPEND_WORLD_VERTEX(corners[1]);
            APPEND_WORLD_VERTEX(corners[3]);
            APPEND_WORLD_VERTEX(corners[2]);
            ++count;
        }
        appendEffectWord(count);
        endEffect();
    }
}

void renderPortalGlow(Portal *portal, PortalTrails *bolt)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    enum { screen = 0 };
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 255.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 95.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = 0x02c37300;
    for (slot = 0; slot < 4; ++slot) {
        if (!bolt->phase[slot])
            continue;
#define CLIP_ARC_POINTS CLIP_PORTAL_FACE
#include "arc_points.inl"
    }
}
