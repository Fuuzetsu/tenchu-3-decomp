#include "blow_effect.h"
#include "cut_quad.h"
#include "linkage.h"
#include "screen.h"
#include "view.h"

extern int effectViewIndex;

DATA_SECTION Vec4 blowTriangle[3] = {
    {0, 0, 1.5f, 1}, {-1.3f, 0, -0.75f, 1}, {1.3f, 0, -0.75f, 1}
};

void drawBlowChips(BlowEffect *hit, BlowChips *chips)
{
    int count = 1, i;
    if (!chips->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderBlowChips(hit, chips);
    }
}

void drawBlowStreaks(BlowEffect *hit, BlowStreaks *streaks)
{
    int count = 1, i;
    if (!streaks->phase[0])
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderBlowStreaks(hit, streaks);
    }
}

void renderBlowChips(BlowEffect *hit, BlowChips *chips)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 20; ++i) {
        if (!chips->life[i])
            continue;
        Vec4 delta;
        Matrix4 transform;
        subtractVector(&delta, &chips->position[i], &hit->origin);
        // All twenty triangles use the first chip's spin and fresh jitter on each draw.
        rotateXYZ(&transform, &identity, chips->rotation);
        translateMatrix(&transform, &transform, &delta);
        rotateXYZ(&transform, &transform, &hit->rotation);
        translateMatrix(&transform, &transform, &hit->origin);
        int j;
        ScreenPoint face[3];
        for (j = 0; j < 3; ++j) {
            delta.x = blowTriangle[j].x + (randomUnit() + -0.5f) * 2;
            delta.y = blowTriangle[j].y + (randomUnit() + -0.5f) * 2;
            delta.z = blowTriangle[j].z + (randomUnit() + -0.5f) * 2;
            delta.w = blowTriangle[j].w;
            applyMatrix(&delta, &transform, &delta);
            face[j].x = FLOAT_COMPONENT(delta.x);
            face[j].y = -delta.y;
            face[j].z = FLOAT_COMPONENT(delta.z);
        }
        face[0].color = (unsigned(chips->alpha[i]) << 24) | 0xff808080;
        face[1].color = (unsigned(chips->alpha[i]) << 24) | 0xff404040;
        face[2].color = (unsigned(chips->alpha[i]) << 24) | 0xff404040;
        test.x = (face[0].x + face[1].x + face[2].x) / 3;
        test.y = (face[0].y + face[1].y + face[2].y) / 3;
        test.z = (face[0].z + face[1].z + face[2].z) / 3;
        test.w = 1;
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &camera);
        if (rejectEffect(effectViewIndex, test))
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleList, BlendOne>)));
        appendEffectFloat(test.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_SOLID_VERTEX(face[0]);
        APPEND_SOLID_VERTEX(face[1]);
        APPEND_SOLID_VERTEX(face[2]);
        endEffect();
    }
}

void renderBlowStreaks(BlowEffect *hit, BlowStreaks *streaks)
{
    ApiMatrix world, camera;
    ApiVector4 center, test;
    int i, drawn;
    TexturedPoint fog[4];
    center = test = ApiVector4(0, 0, 0, 1);
    for (i = 0; i < 10; ++i) {
        center.x += (streaks->points[i][0].x + streaks->points[i][1].x +
                     streaks->points[i][2].x + streaks->points[i][3].x) / 4;
        center.y += (-streaks->points[i][0].y - streaks->points[i][1].y -
                      streaks->points[i][2].y - streaks->points[i][3].y) / 4;
        center.z += (streaks->points[i][0].z + streaks->points[i][1].z +
                     streaks->points[i][2].z + streaks->points[i][3].z) / 4;
    }
    center.x /= 10;
    center.y /= 10;
    center.z /= 10;
    center.w = 1;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(center.x);
    world.rows[3].y = FLOAT_COMPONENT(center.y);
    world.rows[3].z = FLOAT_COMPONENT(center.z);
    fog[0].v = fog[1].v = 64.5f / 256;
    fog[2].v = fog[3].v = 127.5f / 256;
    apiTransform4(&test, &test, &world);
    apiTransform4(&test, &test, &camera);
    if (rejectEffect(effectViewIndex, test))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    appendEffectFloat(test.z);
    appendEffectWord(8);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    for (i = 0, drawn = 0; i < 10; ++i) {
        if (!streaks->timer[i])
            continue;
        if (!streaks->alpha[i])
            continue;
        fog[0].x = streaks->points[i][0].x - center.x;
        fog[0].y = -streaks->points[i][0].y - center.y;
        fog[0].z = streaks->points[i][0].z - center.z;
        fog[1].x = streaks->points[i][1].x - center.x;
        fog[1].y = -streaks->points[i][1].y - center.y;
        fog[1].z = streaks->points[i][1].z - center.z;
        fog[2].x = streaks->points[i][2].x - center.x;
        fog[2].y = -streaks->points[i][2].y - center.y;
        fog[2].z = streaks->points[i][2].z - center.z;
        fog[3].x = streaks->points[i][3].x - center.x;
        fog[3].y = -streaks->points[i][3].y - center.y;
        fog[3].z = streaks->points[i][3].z - center.z;
        fog[0].u = fog[2].u = (streaks->tile[i] * 16.0f + 32.5f) / 256;
        fog[1].u = fog[3].u = fog[0].u + 15.0f / 256;
        fog[0].color = fog[1].color = fog[2].color = fog[3].color =
            (unsigned(streaks->alpha[i]) << 24) | 0x505050;
        APPEND_WORLD_VERTEX(fog[0]);
        APPEND_WORLD_VERTEX(fog[1]);
        APPEND_WORLD_VERTEX(fog[3]);
        APPEND_WORLD_VERTEX(fog[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
