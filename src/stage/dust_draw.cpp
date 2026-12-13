#include "effect_render.h"
#include "effect_vertices.h"
#include "stage_dust.h"

#define DUST_TILE() \
    v[0].u = v[2].u = (dust->tile[i] * 32.0f + 0.5f) / 256; \
    v[1].u = v[3].u = v[0].u + 31.0f / 256

#define SUBMIT_DUST(viewport) \
    apiTransform4(&center, &center, &world); \
    apiTransform4(&center, &center, &view); \
    if (rejectEffect(viewport, center)) \
        continue; \
    beginEffect(viewport); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)); \
    appendEffectFloat(center.z); \
    appendEffectWord(6); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderGroundDust(GroundDust *dust)
{
    ApiMatrix view, world;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = v[0].v + 31.0f / 256;
    for (i = 0; i < 10; ++i) {
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(dust->position[i].x);
        world.rows[3].y = -dust->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(dust->position[i].z);
        v[0].x = -dust->size[i];
        v[1].x = FLOAT_COMPONENT(dust->size[i]);
        v[2].x = -dust->size[i];
        v[3].x = FLOAT_COMPONENT(dust->size[i]);
        v[0].y = -dust->size[i];
        v[1].y = -dust->size[i];
        v[2].y = FLOAT_COMPONENT(dust->size[i]);
        v[3].y = FLOAT_COMPONENT(dust->size[i]);
        v[0].z = 0;
        v[1].z = 0;
        v[2].z = 0;
        v[3].z = 0;
        DUST_TILE();
        unsigned alpha = (unsigned)(dust->alpha[i] * 2.0);
        if (alpha > 255)
            alpha = 255;
        v[0].color = v[1].color = v[2].color = v[3].color = (alpha << 24) | 0x1c1a14;
        SUBMIT_DUST(0);
    }
}

void renderColoredDust(ColoredDust *dust, int screen)
{
    ApiMatrix view, world;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiIdentity(&world);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 32.5f / 256;
    v[2].v = v[3].v = 63.5f / 256;
    for (i = 0; i < 30; ++i) {
        if (!dust->phase[i])
            continue;
        if (!dust->remaining[i])
            continue;
        center = ApiVector4(0, 0, 0, 1);
        apiInverse(&world, 0, &view);
        world.rows[3].x = FLOAT_COMPONENT(dust->position[i].x);
        world.rows[3].y = -dust->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(dust->position[i].z);
        world.rows[3].w = 1;
        v[0].x = -cosine(dust->angle[i]) * dust->size[i];
        v[0].y = -sine(dust->angle[i]) * dust->size[i];
        v[1].x = sine(dust->angle[i]) * dust->size[i];
        v[1].y = -cosine(dust->angle[i]) * dust->size[i];
        v[2].x = -sine(dust->angle[i]) * dust->size[i];
        v[2].y = cosine(dust->angle[i]) * dust->size[i];
        v[3].x = cosine(dust->angle[i]) * dust->size[i];
        v[3].y = sine(dust->angle[i]) * dust->size[i];
        DUST_TILE();
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)dust->alpha[i] << 24) | dust->color;
        SUBMIT_DUST(screen);
    }
}

#undef SUBMIT_DUST
#undef DUST_TILE
