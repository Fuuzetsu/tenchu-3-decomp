#include "effect_render.h"
#include "effect_vertices.h"
#include "model_effects.h"

void renderBreath(Breath *breath)
{
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    for (i = 0; i < 6; ++i) {
        if (!breath->phase[i])
            continue;
        if (!breath->life[i])
            continue;
        if (!breath->alpha[i])
            continue;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(breath->positions[i].x);
        world.rows[3].y = -breath->positions[i].y;
        world.rows[3].z = FLOAT_COMPONENT(breath->positions[i].z);
        v[0].x = -breath->size[i];
        v[0].y = -breath->size[i];
        v[1].x = FLOAT_COMPONENT(breath->size[i]);
        v[1].y = -breath->size[i];
        v[2].x = -breath->size[i];
        v[2].y = FLOAT_COMPONENT(breath->size[i]);
        v[3].x = FLOAT_COMPONENT(breath->size[i]);
        v[3].y = FLOAT_COMPONENT(breath->size[i]);
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)breath->alpha[i] << 24) | 0xffffff;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(0, center))
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(center.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
