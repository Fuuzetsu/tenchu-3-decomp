#include "gero.h"
#include "cut_quad.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION unsigned short geroDropU[2] = {160 * 16 + 8, 208 * 16 + 8};
DATA_SECTION unsigned short geroTrailU[2] = {96 * 16 + 8, 128 * 16 + 8};

#define MARK_U geroMarkU
#define MARK_V geroMarkV
#include "mark_uv.inl"

void drawGeroSpray(void *data)
{
    GeroSpray *emitter = (GeroSpray *)data;
    int numScreens = 1, i, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        for (i = 0; i < 20; ++i) {
            if (!emitter->phase[i])
                continue;
            if (emitter->timer[i] < 66)
                renderGeroDrop(emitter, i);
        }
    }
}

void drawGeroTrails(void *data)
{
    GeroTrails *emitter = (GeroTrails *)data;
    int numScreens = 1, i, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        for (i = 0; i < 5; ++i) {
            if (!emitter->phase[i])
                continue;
            if (emitter->timer[i] < 66)
                renderGeroTrail(emitter, i);
        }
    }
}

void drawGeroMarks(void *data)
{
    GeroMarks *emitter = (GeroMarks *)data;
    int numScreens = 1, i, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        for (i = 0; i < 6; ++i) {
            if (emitter->delay[i] <= 60)
                renderGeroMark(emitter, i);
        }
    }
}

void renderGeroDrop(GeroSpray *spray, int i)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    float size;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    world.rows[3].x = FLOAT_COMPONENT(spray->position[i].x);
    world.rows[3].y = -spray->position[i].y;
    world.rows[3].z = FLOAT_COMPONENT(spray->position[i].z);
    size = FLOAT_COMPONENT(spray->size[i]);
    if (i < 5)
        size = size * 5 / 6;
    v[0].x = -size;
    v[1].x = 0;
    v[2].x = 0;
    v[3].x = FLOAT_COMPONENT(size);
    v[0].y = 0;
    v[1].y = -size;
    v[2].y = FLOAT_COMPONENT(size);
    v[3].y = 0;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[1].u = geroDropU[spray->tile[i]] / 4096.0f;
    v[2].u = v[3].u = v[0].u + 47.0f / 256;
    v[0].v = v[2].v = 0.5f / 256;
    v[1].v = v[3].v = 47.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color =
        (unsigned(spray->alpha[i]) << 24) | 0x808080;
    EMIT_CUT_QUAD(world, view, point, v, BlendOne, 4, return);
}

void renderGeroTrail(GeroTrails *trails, int i)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
#define TRAIL_CORNER(n, frame) \
    v[n].x = FLOAT_COMPONENT(trails->position[i][frame].x); \
    v[n].y = -trails->position[i][frame].y; \
    v[n].z = FLOAT_COMPONENT(trails->position[i][frame].z)
    TRAIL_CORNER(0, 0);
    TRAIL_CORNER(1, trails->length[i]);
    TRAIL_CORNER(2, 0);
    TRAIL_CORNER(3, trails->length[i]);
#undef TRAIL_CORNER
    v[0].y += trails->size[i] * 1;
    v[1].y += trails->size[i] * 2;
    v[2].y -= trails->size[i] * 1;
    v[3].y -= trails->size[i] * 2;
    v[0].u = v[2].u = geroTrailU[trails->tile[i]] / 4096.0f;
    v[1].u = v[3].u = v[0].u + 31.0f / 256;
    v[0].v = v[1].v = 47.5f / 256;
    v[2].v = v[3].v = 0.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color =
        (unsigned(trails->alpha[i]) << 24) | 0x808080;
    EMIT_CUT_QUAD(world, view, point, v, BlendOne, 4, return);
}

void renderGeroMark(GeroMarks *marks, int i)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    int j;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    for (j = 0; j < 4; ++j) {
        v[j].x = marks->corners[i][j].x;
        v[j].y = -marks->corners[i][j].y;
        v[j].z = marks->corners[i][j].z;
        point.x += v[j].x;
        point.y += v[j].y;
        point.z += v[j].z;
    }
    point /= 4;
    point.w = 1;
#define MARK_TEXEL(n) \
    v[n].u = geroMarkU[n][marks->tile[i]] / 4096.0f; \
    v[n].v = geroMarkV[n][marks->tile[i]] / 4096.0f
    MARK_TEXEL(0);
    MARK_TEXEL(1);
    MARK_TEXEL(2);
    MARK_TEXEL(3);
#undef MARK_TEXEL
    v[0].color = v[1].color = v[2].color = v[3].color =
        (unsigned(marks->alpha) << 24) | 0x407030;
    EMIT_CUT_QUAD(world, view, point, v, InverseSourceAlpha, 2, return);
}
