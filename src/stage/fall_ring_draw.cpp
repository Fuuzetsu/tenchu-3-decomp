#include "effect_render.h"
#include "effect_vertices.h"
#include "mission_event.h"
#include "waterfall.h"

#define CHECK_CORNER(k) \
    point.x = FLOAT_COMPONENT(v[k].x); \
    point.y = FLOAT_COMPONENT(v[k].y); \
    point.z = FLOAT_COMPONENT(v[k].z); \
    point.w = 1; \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    clipped[k] = rejectEffect(0, point)

#define DRAW_RING(blend) \
    if (clipped[0] && clipped[1] && clipped[2] && clipped[3]) \
        continue; \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<blend>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderFallRings(FallRings *effect)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].u = v[2].u = 64.5f / 256;
    v[1].u = v[3].u = 127.5f / 256;
    v[0].v = v[1].v = 32.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    for (int i = 0; i < 3; ++i) {
        if (!effect->phase[i])
            continue;
        for (int j = 0; j < 4; ++j) {
            int k, clipped[4];
            v[0].x = FLOAT_COMPONENT(effect->corners[i][j].x);
            v[0].y = -effect->corners[i][j].y + 5;
            v[0].z = FLOAT_COMPONENT(effect->corners[i][j].z);
            v[1].x = FLOAT_COMPONENT(effect->position[i].x);
            v[1].y = -effect->position[i].y + 5;
            v[1].z = FLOAT_COMPONENT(effect->position[i].z);
            v[2].x = FLOAT_COMPONENT(effect->position[i].x);
            v[2].y = -effect->position[i].y + 5;
            v[2].z = FLOAT_COMPONENT(effect->position[i].z);
            v[3].x = FLOAT_COMPONENT(effect->position[i].x);
            v[3].y = -effect->position[i].y + 5;
            v[3].z = FLOAT_COMPONENT(effect->position[i].z);
            v[1].x = FLOAT_COMPONENT(effect->corners[i][j].x);
            v[2].z = FLOAT_COMPONENT(effect->corners[i][j].z);
            for (k = 0; k < 4; ++k) {
                CHECK_CORNER(k);
            }
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned(effect->alpha[i]) << 24) | 0x666678;
            DRAW_RING(BlendOne);
        }
    }
}

void renderFallRipples(FallRipples *effect)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].v = v[1].v = 208.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    for (int i = 0; i < 3; ++i) {
        if (eventCut <= 4)
            continue;
        int j, clipped[4];
        for (j = 0; j < 4; ++j) {
            v[j].x = effect->corners[i][j].x;
            v[j].y = -effect->corners[i][j].y + 5;
            v[j].z = effect->corners[i][j].z;
            CHECK_CORNER(j);
        }
        v[0].u = v[2].u = (effect->tile[i] + 64.5f) / 256;
        v[1].u = v[3].u = v[0].u + 47.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(effect->alpha[i]) << 24) | 0x666678;
        DRAW_RING(InverseSourceAlpha);
    }
}
