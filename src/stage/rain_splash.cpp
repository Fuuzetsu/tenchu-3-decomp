#include "effect_render.h"
#include "effect_vertices.h"
#include "linkage.h"
#include "stage_rain.h"

DATA_SECTION unsigned short rainRingU[4] = {8, 1032, 2056, 3080};
DATA_SECTION unsigned short rainRingV[4] = {8, 8, 8, 8};

#define RAIN_FAN() \
    apiTransform4(&center, &center, &world); \
    apiTransform4(&center, &center, &view); \
    if (rejectEffect(0, center)) \
        continue; \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleFan, BlendOne>))); \
    appendEffectFloat(center.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_WORLD_VERTEX(v[4]); \
    APPEND_WORLD_VERTEX(v[0]); \
    APPEND_WORLD_VERTEX(v[1]); \
    APPEND_WORLD_VERTEX(v[3]); \
    APPEND_WORLD_VERTEX(v[2]); \
    APPEND_WORLD_VERTEX(v[0]); \
    appendEffectWord(6); \
    endEffect()

void renderRainRings(StageRain *rain, RainRings *rings, int frame)
{
    int count = 16;
    ApiMatrix base, view, world;
    ApiVector4 center;
    TexturedPoint v[5];
    int i;
    limitRainCount(&count, &rain->center);
    effectView(0, &view);
    v[0].z = 0.0f;
    v[1].x = 0.0f;
    v[2].x = 0.0f;
    v[3].z = 0.0f;
    v[0].y = v[1].y = v[2].y = v[3].y = v[4].y = 5.0f;
    v[4].x = v[4].z = 0.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x282828;
    for (i = 0; i < count; ++i) {
        if (rings->position[i].x < 3400 && rings->position[i].z > -6850 && rings->position[i].z < -4750)
            continue;
        if (rings->position[i].x > 8400 && rings->position[i].x < 9600 && rings->position[i].z < -2600)
            continue;
        center = ApiVector4(0, 0, 0, 1);
        apiTranslation(&world, rings->position[i].x, -rings->position[i].y, rings->position[i].z);
        v[0].x = FLOAT_COMPONENT(rings->size[i]);
        v[1].z = FLOAT_COMPONENT(rings->size[i]);
        v[2].z = -rings->size[i];
        v[3].x = -rings->size[i];
        v[0].u = v[2].u = rainRingU[frame] / 4096.0f;
        v[1].u = v[3].u = v[0].u + 63.5f / 256.0f;
        v[0].v = v[1].v = rainRingV[frame] / 4096.0f;
        v[2].v = v[3].v = v[0].v + 63.5f / 256.0f;
        v[4].u = (v[0].u + v[1].u + v[2].u + v[3].u) / 4.0f;
        v[4].v = (v[0].v + v[1].v + v[2].v + v[3].v) / 4.0f;
        v[4].color = ((unsigned)(rings->alpha[i] / 2) << 24) | 0x505050;
        RAIN_FAN();
    }
}

void renderRainSpray(StageRain *rain, RainSpray *spray, int frame)
{
    int count = 24;
    ApiMatrix base, view, world;
    ApiVector4 center;
    TexturedPoint v[5];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    v[4].x = v[4].y = v[4].z = v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].v = v[1].v = 96.5f / 256.0f;
    v[2].v = v[3].v = 127.5f / 256.0f;
    v[4].v = (v[0].v + v[1].v + v[2].v + v[3].v) / 4.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x282828;
    limitRainCount(&count, &rain->center);
    for (i = 0; i < count; ++i) {
        // The first sheltered point ends the entire spray batch.
        if (spray->position[i].x < 3400 && spray->position[i].z > -6850 && spray->position[i].z < -4750)
            return;
        if (spray->position[i].x > 8400 && spray->position[i].x < 9600 && spray->position[i].z < -2600)
            return;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(spray->position[i].x);
        world.rows[3].y = -spray->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(spray->position[i].z);
        v[0].x = -spray->size[i];
        v[0].y = -spray->size[i];
        v[1].x = FLOAT_COMPONENT(spray->size[i]);
        v[1].y = -spray->size[i];
        v[2].x = -spray->size[i];
        v[2].y = FLOAT_COMPONENT(spray->size[i]);
        v[3].x = FLOAT_COMPONENT(spray->size[i]);
        v[3].y = FLOAT_COMPONENT(spray->size[i]);
        v[0].u = v[2].u = (frame * 32 + 0.5f) / 256.0f;
        v[1].u = v[3].u = v[0].u + 31.0f / 256.0f;
        v[4].u = (v[0].u + v[1].u + v[2].u + v[3].u) / 4.0f;
        v[4].color = ((unsigned)(spray->alpha[i] / 2) << 24) | 0x505050;
        RAIN_FAN();
    }
}

#undef RAIN_FAN

void drawRainRings(StageRain *rain, RainRings *rings, int frame)
{
    renderRainRings(rain, rings, frame);
}

void drawRainSpray(StageRain *rain, RainSpray *spray, int frame)
{
    renderRainSpray(rain, spray, frame);
}
