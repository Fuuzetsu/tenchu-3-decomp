#include "effect_render.h"
#include "effect_vertices.h"
#include "stage9_boss.h"

void drawMayuLines(MayuSpark *bolt)
{
    ApiMatrix viewMatrix, identityMatrix;
    TexturedPoint corners[4];
    effectView(0, &viewMatrix);
    apiIdentity(&identityMatrix);
    corners[0].u = corners[2].u = 32.5f / 256;
    corners[1].u = corners[3].u = 63.5f / 256;
    corners[0].v = corners[1].v = 128.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (int arc = 0; arc < 4; ++arc) {
        if (!bolt->phase[arc])
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
        appendEffectFloat(0);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&identityMatrix);
        int drawn = 0;
        for (int j = 0; j < 11; ++j) {
            corners[0].x = bolt->point[arc][j].x - bolt->width[arc][j];
            corners[1].x = bolt->point[arc][j].x + bolt->width[arc][j];
            corners[2].x = bolt->point[arc][j + 1].x - bolt->width[arc][j + 1];
            corners[3].x = bolt->point[arc][j + 1].x + bolt->width[arc][j + 1];
            corners[0].y = -bolt->point[arc][j].y;
            corners[1].y = -bolt->point[arc][j].y;
            corners[2].y = -bolt->point[arc][j + 1].y;
            corners[3].y = -bolt->point[arc][j + 1].y;
            corners[0].z = FLOAT_COMPONENT(bolt->point[arc][j].z);
            corners[1].z = FLOAT_COMPONENT(bolt->point[arc][j].z);
            corners[2].z = FLOAT_COMPONENT(bolt->point[arc][j + 1].z);
            corners[3].z = FLOAT_COMPONENT(bolt->point[arc][j + 1].z);
            unsigned char fade[2];
            fade[0] = (unsigned char)((12 - j) * 2);
            fade[1] = (unsigned char)((12 - j - 1) * 2);
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | 0x808080;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | 0x808080;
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

#define MAYU_QUAD(xPos, yPos, zPos) \
    face[0].x = -test.x + (xPos) - 112; \
    face[1].x = -test.x + (xPos) + 112; \
    face[2].x = -test.x + (xPos) - 112; \
    face[3].x = -test.x + (xPos) + 112; \
    face[0].y = -test.y + (yPos) - 112; \
    face[1].y = -test.y + (yPos) - 112; \
    face[2].y = -test.y + (yPos) + 112; \
    face[3].y = -test.y + (yPos) + 112; \
    face[0].z = -test.z + (zPos); \
    face[1].z = -test.z + (zPos); \
    face[2].z = -test.z + (zPos); \
    face[3].z = -test.z + (zPos); \
    APPEND_WORLD_VERTEX(face[0]); \
    APPEND_WORLD_VERTEX(face[1]); \
    APPEND_WORLD_VERTEX(face[3]); \
    APPEND_WORLD_VERTEX(face[2]); \
    ++count

void drawMayuPoints(MayuSpark *bolt)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(0, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 64.5f / 256;
    face[1].u = face[3].u = 95.5f / 256;
    face[0].v = face[1].v = 96.5f / 256;
    face[2].v = face[3].v = 127.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = 0x04680000;
    for (slot = 0; slot < 4; ++slot) {
        if (!bolt->phase[slot])
            continue;
        if (!bolt->life[slot])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        int point, count;
        for (point = 0; point < 12; ++point) {
            test.x += bolt->point[slot][point].x;
            test.y += -bolt->point[slot][point].y;
            test.z += bolt->point[slot][point].z;
        }
        test /= 12;
        test.w = 1;
        world.rows[3].x = FLOAT_COMPONENT(test.x);
        world.rows[3].y = FLOAT_COMPONENT(test.y);
        world.rows[3].z = FLOAT_COMPONENT(test.z);
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(subtractTextureQuads));
        appendEffectFloat(0);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        count = 0;
        for (point = 0; point < 12; ++point) {
            MAYU_QUAD(bolt->point[slot][point].x, -bolt->point[slot][point].y, bolt->point[slot][point].z);
            // The second quad is at half the difference, without adding the previous position.
            if (point) {
                MAYU_QUAD((bolt->point[slot][point].x - bolt->point[slot][point - 1].x) / 2,
                          -(bolt->point[slot][point].y - bolt->point[slot][point - 1].y) / 2,
                          (bolt->point[slot][point].z - bolt->point[slot][point - 1].z) / 2);
            }
        }
        appendEffectWord(count);
        endEffect();
    }
}
