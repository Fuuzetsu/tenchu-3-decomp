#include "cut_quad.h"
#include "lava.h"
#include "view.h"

void renderLavaSpray(LavaSpray *effect, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < 16; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        float cosineSize = cosine(effect->angle[i]) * effect->size[i];
        float sineSize = sine(effect->angle[i]) * effect->size[i];
        v[0].x = 0.0f - cosineSize;
        v[0].y = 0.0f - sineSize;
        v[1].x = FLOAT_COMPONENT(sineSize);
        v[1].y = 0.0f - cosineSize;
        v[2].x = 0.0f - sineSize;
        v[2].y = FLOAT_COMPONENT(cosineSize);
        v[3].x = FLOAT_COMPONENT(cosineSize);
        v[3].y = FLOAT_COMPONENT(sineSize);
        v[0].u = v[2].u = (effect->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(effect->alpha[i]) << 24) | ((effect->alpha[i] >> 1) << 16) |
            ((effect->alpha[i] >> 1) << 8) | (effect->alpha[i] >> 1);
        point = ApiVector4(0, 0, 0, 1);
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
        if (i < 8)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}

void renderLavaSmoke(LavaSmoke *effect)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < 50; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        if (primaryCamera->eye.z > -2700 && i % 4 < 2)
            continue;
#include "steam_quad.inl"
        if (i % 2)
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0x7b7869;
        else
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0x943000;
        v[1].color = v[2].color = v[3].color = v[0].color;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
    }
}
