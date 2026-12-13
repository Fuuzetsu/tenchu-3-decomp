#include "cut_quad.h"
#include "effect_surface.h"
#include "hadou.h"
#include "screen.h"
#include "spark_jitter.h"

void updateHadouArcs(Hadou *effect, HadouArcs *bolt)
{
    int arc, j;
    Vec4 delta, randomShift;
    for (arc = 0; arc < 4; ++arc) {
        switch (bolt->phase[arc]) {
        case 0:
            if (bolt->delay[arc]) {
                --bolt->delay[arc];
                subtractVector(&delta, &effect->center, &effect->previous);
                for (j = 0; j < 8; ++j)
                    addVector(&bolt->point[arc][j], &bolt->point[arc][j], &delta);
            } else {
                SPARK_JITTER(bolt->rotation[arc], 6.2831855f);
                bolt->angle[arc] = (randomUnit() + -0.5f) * 6.2831855f;
                bolt->point[arc][0].x = sine(bolt->angle[arc]) * effect->radius;
                bolt->point[arc][0].z = cosine(bolt->angle[arc]) * effect->radius;
                bolt->point[arc][0].y = bolt->point[arc][0].w = 0;
                orientEffectPoint(&bolt->point[arc][0], &effect->center, &bolt->point[arc][0], &bolt->rotation[arc]);
                subtractVector(&delta, &effect->center, &bolt->point[arc][0]);
                scaleXYZ(&delta, &delta, 0.08f);
                for (j = 1; j < 8; ++j) {
                    SPARK_JITTER(randomShift, 3);
                    addVector(&bolt->point[arc][j], &bolt->point[arc][j - 1], &delta);
                    addVector(&bolt->point[arc][j], &bolt->point[arc][j], &randomShift);
                }
                bolt->width[arc][0] = bolt->width[arc][7] = 0.2f;
                for (j = 1; j < 7; ++j)
                    bolt->width[arc][j] = randomUnit() * 0.7f + 0.5f;
                bolt->life[arc] = (short)randomBelow(4);
                ++bolt->phase[arc];
            }
            break;
        case 1:
            subtractVector(&delta, &effect->center, &effect->previous);
            for (j = 0; j < 8; ++j)
                addVector(&bolt->point[arc][j], &bolt->point[arc][j], &delta);
            for (j = 1; j < 8; ++j) {
                SPARK_JITTER(randomShift, 3);
                addVector(&bolt->point[arc][j], &bolt->point[arc][j], &randomShift);
            }
            if (bolt->life[arc])
                --bolt->life[arc];
            else {
                bolt->delay[arc] = (short)randomBelow(10);
                bolt->phase[arc] = 0;
            }
        }
    }
    drawHadouArcs(effect, bolt);
}

void drawHadouArcs(Hadou *effect, HadouArcs *bolt)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderHadouArcs(effect, bolt, i);
}

void renderHadouArcs(Hadou *effect, HadouArcs *bolt, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint corners[4];
    int arc, drawn, j;
    effectView(screen, &camera);
    apiIdentity(&world);
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    corners[0].v = corners[1].v = 144.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (arc = 0; arc < 4; ++arc) {
        if (!bolt->phase[arc])
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        appendEffectFloat(0);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        drawn = 0;
        for (j = 0; j < 7; ++j) {
#include "arc_segment.inl"
            unsigned char fade[2];
            fade[0] = (unsigned char)((8 - j) * 10);
            fade[1] = (unsigned char)((8 - j - 1) * 10);
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | 0x6280b2;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | 0x6280b2;
            APPEND_WORLD_VERTEX(corners[0]);
            APPEND_WORLD_VERTEX(corners[1]);
            APPEND_WORLD_VERTEX(corners[3]);
            APPEND_WORLD_VERTEX(corners[2]);
            ++drawn;
        }
        appendEffectWord(drawn);
        endEffect();
    }
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    corners[0].u = corners[2].u = 224.5f / 256;
    corners[1].u = corners[3].u = 255.5f / 256;
    corners[0].v = corners[1].v = 64.5f / 256;
    corners[2].v = corners[3].v = 95.5f / 256;
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = 0x04788a80;
    for (arc = 0; arc < 4; ++arc) {
        if (!bolt->phase[arc])
            continue;
        if (!bolt->life[arc])
            continue;
#define SHARED_ARC_INDICES
#define sample j
#define slot arc
#define face corners
#define ARC_RADIUS 10
#include "arc_points.inl"
#undef face
#undef slot
#undef sample
#undef SHARED_ARC_INDICES
    }
}
