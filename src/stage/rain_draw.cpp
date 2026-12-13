#include "effect_render.h"
#include "effect_vertices.h"
#include "linkage.h"
#include "stage_rain.h"
#include "terrain.h"

DATA_SECTION Vec4 rainLeafCorners[4] = {
    {10, 0, 0, 0}, {0, 0, 10, 0}, {0, 0, -10, 0}, {-10, 0, 0, 0}
};
DATA_SECTION unsigned short rainLeafColumns[2] = {1032, 1288};

#define RAIN_QUAD(blend) \
    apiTransform4(&center, &center, &view); \
    if (rejectEffect(0, center)) \
        continue; \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<blend>)); \
    appendEffectFloat(center.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderRainStreaks(StageRain *rain, RainStreaks *streaks)
{
    int count = 32;
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiIdentity(&world);
    v[0].u = v[2].u = 96.0f / 256.0f;
    v[1].u = v[3].u = 111.0f / 256.0f;
    v[0].v = v[1].v = 96.0f / 256.0f;
    v[2].v = v[3].v = 111.0f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x28808080;
    for (i = 0; i < count; ++i) {
        int j;
        Vec4 points[2], sample;
        if (!streaks->state[i])
            continue;
        if (streaks->lines[i][RainHead].x < 3400 && streaks->lines[i][RainHead].z > -6850 &&
            streaks->lines[i][RainHead].z < -4750)
            continue;
        if (streaks->lines[i][RainHead].x > 8400 && streaks->lines[i][RainHead].x < 9600 &&
            streaks->lines[i][RainHead].z < -2600)
            continue;
        for (j = 0; j < 2; ++j) {
            copyVector(&points[j], &streaks->lines[i][j]);
            points[j].w = 1.0f;
        }
        copyVector(&sample, &points[0]);
        sample.y = 1.0f;
        if (points[0].y >= terrainHeight(&sample))
            continue;
        v[0].x = points[0].x - 25.0f;
        v[1].x = points[0].x + 25.0f;
        v[2].x = points[1].x - 25.0f;
        v[3].x = points[1].x + 25.0f;
        v[0].y = -points[0].y;
        v[1].y = -points[0].y;
        v[2].y = -points[1].y;
        v[3].y = -points[1].y;
        v[0].z = FLOAT_COMPONENT(points[0].z);
        v[1].z = FLOAT_COMPONENT(points[0].z);
        v[2].z = FLOAT_COMPONENT(points[1].z);
        v[3].z = FLOAT_COMPONENT(points[1].z);
        center = ApiVector4(0, 0, 0, 1);
        for (j = 0; j < 4; ++j) {
            center.x += v[j].x;
            center.y += v[j].y;
            center.z += v[j].z;
        }
        center /= 4.0f;
        center.w = 1.0f;
        apiTransform4(&center, &center, &world);
        RAIN_QUAD(BlendOne);
    }
}

void renderRainMist(StageRain *rain, RainMist *mist)
{
    int count = 16;
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    v[0].y = v[1].x = v[2].x = v[3].y = 0.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].u = v[2].u = 0.5f / 256.0f;
    v[1].u = v[3].u = 63.5f / 256.0f;
    v[0].v = v[1].v = 192.5f / 256.0f;
    v[2].v = v[3].v = 255.5f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x08606060;
    limitRainCount(&count, &rain->center);
    for (i = 0; i < count; ++i) {
        Vec4 sample;
        if (!mist->state[i])
            continue;
        if (mist->position[i].x > 8400 && mist->position[i].x < 9600 && mist->position[i].z < -2600)
            continue;
        copyVector(&sample, &mist->position[i]);
        sample.y = 1.0f;
        if (mist->position[i].y >= terrainHeight(&sample))
            continue;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(mist->position[i].x);
        world.rows[3].y = -mist->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(mist->position[i].z);
        v[0].x = -mist->size[i];
        v[1].y = FLOAT_COMPONENT(mist->size[i]);
        v[2].y = -mist->size[i];
        v[3].x = FLOAT_COMPONENT(mist->size[i]);
        apiTransform4(&center, &center, &world);
        RAIN_QUAD(BlendOne);
    }
}

void renderRainLeaves(StageRain *rain, RainLeaves *leaves)
{
    int count = 5;
    ApiMatrix base, view, world, rotation;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    v[0].v = v[2].v = 96.5f / 256.0f;
    v[1].v = v[3].v = 111.5f / 256.0f;
    limitRainCount(&count, &rain->center);
    for (i = 0; i < count; ++i) {
        if (leaves->position[i].x > 8400 && leaves->position[i].x < 9600 && leaves->position[i].z < -2600)
            continue;
        apiTranslation(&world, leaves->position[i].x, -leaves->position[i].y, leaves->position[i].z);
        apiYawPitchRoll(&rotation, leaves->rotation[i].y, leaves->rotation[i].x, leaves->rotation[i].z);
        world = rotation * world;
        center = ApiVector4(0, 0, 0, 1);
        int j;
        Vec4 sample;
        for (j = 0; j < 4; ++j) {
            v[j].x = rainLeafCorners[j].x;
            v[j].y = rainLeafCorners[j].y;
            v[j].z = rainLeafCorners[j].z;
            center.x += rainLeafCorners[j].x;
            center.y += rainLeafCorners[j].y;
            center.z += rainLeafCorners[j].z;
        }
        center /= 4.0f;
        center.w = 1.0f;
        apiTransform4(&center, &center, &world);
        sample.x = FLOAT_COMPONENT(center.x);
        sample.y = 1.0f;
        sample.z = FLOAT_COMPONENT(center.z);
        sample.w = FLOAT_COMPONENT(center.w);
        if (-center.y >= terrainHeight(&sample))
            continue;
        v[0].u = v[1].u = rainLeafColumns[i % 2] / 4096.0f;
        v[2].u = v[3].u = v[0].u + 15.0f / 256.0f;
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)leaves->alpha[i] << 24) | 0xa87030;
        RAIN_QUAD(InverseSourceAlpha);
    }
}

#undef RAIN_QUAD

void drawRainStreaks(StageRain *rain, RainStreaks *streaks)
{
    renderRainStreaks(rain, streaks);
}

void drawRainMist(StageRain *rain, RainMist *mist)
{
    renderRainMist(rain, mist);
}

void drawRainLeaves(StageRain *rain, RainLeaves *leaves)
{
    if (!leaves->state)
        return;
    renderRainLeaves(rain, leaves);
}
