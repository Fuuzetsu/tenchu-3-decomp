#include "effect_render.h"
#include "effect_vertices.h"
#include "surface_effects.h"

extern int effectViewIndex;

void renderFootWaterSplash(FootWaterSplash *ripples)
{
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    for (i = 0; i < ripples->count; ++i) {
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(ripples->position[i].x);
        world.rows[3].y = -ripples->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(ripples->position[i].z);
        v[0].u = v[2].u = (ripples->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = (ripples->tile[i] * 32 + 31.5f) / 256;
        v[0].x = -ripples->radius;
        v[0].z = -ripples->radius;
        v[1].x = FLOAT_COMPONENT(ripples->radius);
        v[1].z = -ripples->radius;
        v[2].x = -ripples->radius;
        v[2].z = FLOAT_COMPONENT(ripples->radius);
        v[3].x = FLOAT_COMPONENT(ripples->radius);
        v[3].z = FLOAT_COMPONENT(ripples->radius);
        v[0].y = v[1].y = v[2].y = v[3].y = 0;
        int fade, step;
        if (ripples->count > 1) {
            fade = 30;
            if (ripples->life > fade) {
                step = fade / 10;
                fade = 10 - (ripples->life - fade);
                v[0].color = ((unsigned)(fade * 4 * step) << 24) | 0x151515;
            } else
                v[0].color = ((unsigned)(ripples->life * 4) << 24) | 0x151515;
        } else {
            fade = 44;
            if (ripples->life > fade) {
                step = fade / 16;
                fade = 16 - (ripples->life - fade);
                v[0].color = ((unsigned)(fade * 2 * step) << 24) | 0x151515;
            } else
                v[0].color = ((unsigned)(ripples->life * 2) << 24) | 0x151515;
        }
        v[1].color = v[2].color = v[3].color = v[0].color;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(center.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
