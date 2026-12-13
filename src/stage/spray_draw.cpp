#include "effect_render.h"
#include "effect_vertices.h"
#include "stage.h"
#include "stage_ripple.h"

extern int effectViewIndex;

#define SUBMIT_SPRAY(blend) \
    apiTransform4(&center, &center, &world); \
    apiTransform4(&center, &center, &view); \
    if (rejectEffect(effectViewIndex, center)) \
        return; \
    beginEffect(effectViewIndex); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<blend>)); \
    appendEffectFloat(center.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderStandingSpray(WaterSpray *spray, int i, int axis)
{
    ApiMatrix world, view;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    if (!spray->life[i])
        return;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(spray->position[i].x);
    world.rows[3].y = -spray->position[i].y;
    world.rows[3].z = FLOAT_COMPONENT(spray->position[i].z);
    if (axis) {
        v[0].x = 0;
        v[0].z = -40;
        v[1].x = 0;
        v[1].z = 40;
        v[2].x = 0;
        v[2].z = -40;
        v[3].x = 0;
        v[3].z = 40;
    } else {
        v[0].x = -40;
        v[0].z = 0;
        v[1].x = 40;
        v[1].z = 0;
        v[2].x = -40;
        v[2].z = 0;
        v[3].x = 40;
        v[3].z = 0;
    }
    v[0].y = -spray->size[i];
    v[1].y = -spray->size[i];
    v[2].y = FLOAT_COMPONENT(spray->size[i]);
    v[3].y = FLOAT_COMPONENT(spray->size[i]);
    v[0].u = v[2].u = (spray->tile[i] * 48 + 64.5f) / 256;
    v[1].u = v[3].u = (spray->tile[i] * 48 + 111.5f) / 256;
    v[0].v = v[1].v = 112.5f / 256;
    v[2].v = v[3].v = 159.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)(spray->alpha[i] / 5) << 24) | 0x505050;
    SUBMIT_SPRAY(InverseSourceAlpha);
}

void renderWaterSpray(WaterSpray *spray, int i)
{
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    float alpha;
    effectView(effectViewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    world.rows[3].x = FLOAT_COMPONENT(spray->position[i].x);
    world.rows[3].y = -spray->position[i].y;
    world.rows[3].z = FLOAT_COMPONENT(spray->position[i].z);
    v[0].x = -spray->size[i];
    v[0].y = -spray->size[i];
    v[0].z = 0;
    v[1].x = -spray->size[i];
    v[1].y = FLOAT_COMPONENT(spray->size[i]);
    v[1].z = 0;
    v[2].x = FLOAT_COMPONENT(spray->size[i]);
    v[2].y = -spray->size[i];
    v[2].z = 0;
    v[3].x = FLOAT_COMPONENT(spray->size[i]);
    v[3].y = FLOAT_COMPONENT(spray->size[i]);
    v[3].z = 0;
    v[0].u = v[1].u = (spray->tile[i] * 48.0f + 64.5f) / 256;
    v[2].u = v[3].u = (spray->tile[i] * 48.0f + 111.5f) / 256;
    v[0].v = v[2].v = 160.5f / 256;
    v[1].v = v[3].v = 207.5f / 256;
    alpha = spray->alpha[i] * 2.0f;
    if (alpha > 255)
        alpha = 255;
    if (currentStage == 5)
        v[0].color = ((unsigned)(unsigned char)(unsigned)alpha << 24) | 0x400000;
    else
        v[0].color = ((unsigned)(unsigned char)(unsigned)alpha << 24) | 0x3c3c3c;
    v[1].color = v[2].color = v[3].color = v[0].color;
    SUBMIT_SPRAY(BlendOne);
}

#undef SUBMIT_SPRAY
