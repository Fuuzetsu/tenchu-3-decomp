#include "ayame_sparks.h"
#include "effect_render.h"
#include "effect_vertices.h"

void drawSparkArcs(AyameSparks *effect, SparkArcs *bolt)
{
    drawSparkLines(effect, bolt);
    drawSparkPoints(effect, bolt);
}

void drawSparkLines(AyameSparks *effect, SparkArcs *bolt)
{
    ApiMatrix viewMatrix, identityMatrix;
    TexturedPoint corners[4];
    effectView(0, &viewMatrix);
    apiIdentity(&identityMatrix);
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    corners[0].v = corners[1].v = 144.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (int arc = 0; arc < 20; ++arc) {
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        appendEffectFloat(0);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&identityMatrix);
        int drawn = 0;
        for (int j = 0; j < 7; ++j) {
#include "arc_segment.inl"
            unsigned char fade[2];
            if (!bolt->delay[arc]) {
                fade[0] = (unsigned char)((8 - j) * 10);
                fade[1] = (unsigned char)((8 - j - 1) * 10);
            } else {
                fade[0] = (unsigned char)(bolt->delay[arc] * 5);
                fade[1] = (unsigned char)((bolt->delay[arc] - 1) * 5);
            }
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | 0x602020;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | 0x602020;
            APPEND_WORLD_VERTEX(corners[0]);
            APPEND_WORLD_VERTEX(corners[1]);
            APPEND_WORLD_VERTEX(corners[3]);
            APPEND_WORLD_VERTEX(corners[2]);
            ++drawn;
        }
        appendEffectWord(drawn);
        endEffect();
    }
}

void drawSparkPoints(AyameSparks *effect, SparkArcs *bolt)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(0, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 160.5f / 256;
    face[1].u = face[3].u = 191.5f / 256;
    face[0].v = face[1].v = 96.5f / 256;
    face[2].v = face[3].v = 127.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = 0x026e80b2;
    for (slot = 0; slot < 20; ++slot) {
        enum { screen = 0 };
#include "arc_points.inl"
    }
}
