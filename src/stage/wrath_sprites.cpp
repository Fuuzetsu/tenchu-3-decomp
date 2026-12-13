#include "effect_render.h"
#include "effect_vertices.h"
#include "view.h"
#include "wrath.h"
#include "wrath_color.h"

extern int effectViewIndex;

#define WRATH_QUAD(texture)                       \
    appendEffectWord(texture);                    \
    appendEffectWord(WorldTextureFormat);         \
    appendEffectWord(sizeof(TexturedPoint));       \
    appendEffectMatrix(&world);                   \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);           \
    endEffect()

void renderWrathGlow(Wrath *cast, WrathGlow *glow)
{
    ApiMatrix view, world;
    ApiVector4 center;
    TexturedPoint v[4];
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    center = ApiVector4(0, 0, 0, 1);
    world.rows[3].x = FLOAT_COMPONENT(cast->center.x);
    world.rows[3].y = -(cast->center.y - 2);
    world.rows[3].z = FLOAT_COMPONENT(cast->center.z);
    v[0].x = -cast->radius;
    v[0].z = -cast->radius;
    v[1].x = FLOAT_COMPONENT(cast->radius);
    v[1].z = -cast->radius;
    v[2].x = -cast->radius;
    v[2].z = FLOAT_COMPONENT(cast->radius);
    v[3].x = FLOAT_COMPONENT(cast->radius);
    v[3].z = FLOAT_COMPONENT(cast->radius);
    v[0].y = v[1].y = v[2].y = v[3].y = 0;
    v[0].u = 0.875f;
    v[0].v = 0.25f;
    v[1].u = 1;
    v[1].v = 0.25f;
    v[2].u = 0.875f;
    v[2].v = 0.375f;
    v[3].u = 1;
    v[3].v = 0.375f;
    v[0].color = v[1].color = v[2].color = v[3].color = WRATH_COLOR(glow->alpha, cast->color);
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    appendEffectFloat(center.z);
    WRATH_QUAD(6);
}

void renderWrathSparks(Wrath *cast, WrathSparks *sparks, int screen)
{
    ApiMatrix view, world;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 160.5f / 256;
    v[1].u = v[3].u = 191.5f / 256;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    // Motion runs for six sparks, drawing stops after the fifth.
    for (i = 0; i < 5; ++i) {
        world.rows[3].x = FLOAT_COMPONENT(sparks->position[i].x);
        world.rows[3].y = -sparks->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(sparks->position[i].z);
        v[0].x = -sparks->size[i];
        v[1].x = FLOAT_COMPONENT(sparks->size[i]);
        v[2].x = -sparks->size[i];
        v[3].x = FLOAT_COMPONENT(sparks->size[i]);
        v[0].y = -sparks->size[i];
        v[1].y = -sparks->size[i];
        v[2].y = FLOAT_COMPONENT(sparks->size[i]);
        v[3].y = FLOAT_COMPONENT(sparks->size[i]);
        v[0].color = v[1].color = v[2].color = v[3].color = WRATH_COLOR(sparks->alpha[i], cast->color);
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(0);
        WRATH_QUAD(2);
    }
}

void renderWrathSmoke(WrathSmoke *smoke, int screen)
{
    ApiMatrix world, view;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[2].v = 0.5f / 256;
    v[1].v = v[3].v = 31.5f / 256;
    for (i = 0; i < 30; ++i) {
        if (!smoke->phase[i])
            continue;
        if (!smoke->remaining[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(smoke->position[i].x);
        world.rows[3].y = -smoke->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(smoke->position[i].z);
        v[0].x = -smoke->size[i];
        v[0].y = -smoke->size[i] * viewports[screen].scaleY;
        v[1].x = FLOAT_COMPONENT(smoke->size[i]);
        v[1].y = -smoke->size[i] * viewports[screen].scaleY;
        v[2].x = -smoke->size[i];
        v[2].y = smoke->size[i] * viewports[screen].scaleY;
        v[3].x = FLOAT_COMPONENT(smoke->size[i]);
        v[3].y = smoke->size[i] * viewports[screen].scaleY;
        v[0].u = v[1].u = (smoke->tile[i] * 32.0f + 0.5f) / 256;
        v[2].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(smoke->alpha[i]) << 24) | 0x828278;
        // The matrix uses screen, but the queue is selected by the last global view.
        beginEffect(effectViewIndex);
        if (i % 2)
            appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(0);
        WRATH_QUAD(6);
    }
}

void renderWrathRings(Wrath *cast, WrathRings *layer)
#include "wrath_faces.inl"

void renderWrathPlanes(Wrath *cast, WrathPlanes *layer)
#include "wrath_faces.inl"
