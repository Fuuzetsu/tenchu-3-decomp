#include "fire_breath.h"
#include "effect_render.h"
#include "effect_vertices.h"

// Both split-screen passes use the first camera and the first queue.
void renderFireBreath(FireBreath *flame)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    for (i = 0; i < 60; ++i) {
        if (!flame->timer[i])
            continue;
        if (!flame->phase[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(flame->position[i].x);
        world.rows[3].y = -flame->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(flame->position[i].z);
        float rx = cosine(flame->angle[i]) * flame->size[i];
        float ry = sine(flame->angle[i]) * flame->size[i];
        v[0].x = -rx;
        v[0].y = -ry;
        v[1].x = ry;
        v[1].y = -rx;
        v[2].x = -ry;
        v[2].y = rx;
        v[3].x = rx;
        v[3].y = ry;
        v[0].u = v[2].u = (flame->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        if (i < 30)
            v[0].v = v[1].v = 160.5f / 256;
        else if (i < 45)
            v[0].v = v[1].v = 64.5f / 256;
        else
            v[0].v = v[1].v = 224.5f / 256;
        v[2].v = v[3].v = v[0].v + 31.0f / 256;
        if (i < 30)
            v[0].color = (unsigned(flame->alpha[i]) << 24) | 0x703010;
        else if (i < 45)
            v[0].color = (unsigned(flame->alpha[i]) << 24) | 0x707070;
        else
            v[0].color = (unsigned(flame->alpha[i]) << 24) | 0x484040;
        v[1].color = v[2].color = v[3].color = v[0].color;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(0, point))
            continue;
        beginEffect(0);
        if (i < 30)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
