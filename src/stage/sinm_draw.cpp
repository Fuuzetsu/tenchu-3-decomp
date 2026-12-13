#include "sinm.h"
#include "cut_quad.h"

#define SINM_TINT(rgb) \
    v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(effect->alpha[i]) << 24) | (rgb)

#define COLOR_SINM() \
    if (!effect->color) { \
        SINM_TINT(0x80b0ff); \
    } else if (effect->color == SinmViolet) { \
        SINM_TINT(0xff90ff); \
    } else if (effect->color == SinmGold) { \
        SINM_TINT(0xffff00); \
    } else { \
        SINM_TINT(0xc02020); \
    }

#define POSITION_SINM() \
    point = ApiVector4(0, 0, 0, 1); \
    world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x); \
    world.rows[3].y = -effect->position[i].y; \
    world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z)

void renderSinm(SinmEffect *effect, int screen)
{
    ApiMatrix view, world;
    ApiVector4 point;
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    for (i = 0; i < 4; ++i) {
        TexturedPoint v[4];
        if (effect->remaining[i] >= 12)
            continue;
        if (effect->remaining[i] <= 0)
            continue;
        POSITION_SINM();
        v[0].x = -effect->size[i];
        v[1].x = FLOAT_COMPONENT(effect->size[i]);
        v[2].x = -effect->size[i];
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[0].y = -effect->size[i];
        v[1].y = -effect->size[i];
        v[2].y = FLOAT_COMPONENT(effect->size[i]);
        v[3].y = FLOAT_COMPONENT(effect->size[i]);
        v[0].z = 0;
        v[1].z = 0;
        v[2].z = 0;
        v[3].z = 0;
        v[0].u = 128.5f / 256;
        v[0].v = 128.5f / 256;
        v[1].u = v[0].u + 63.0f / 256;
        v[1].v = 128.5f / 256;
        v[2].u = 128.5f / 256;
        v[2].v = v[0].v + 63.0f / 256;
        v[3].u = v[0].u + 63.0f / 256;
        v[3].v = v[0].v + 63.0f / 256;
        COLOR_SINM();
        QUEUE_EFFECT_QUAD(screen, world, view, point, v, drawTextureQuad<BlendOne>, 2, continue);
    }
}

void renderSinmMotes(SinmMotes *effect)
{
    ApiMatrix view, world;
    ApiVector4 point;
    int i;
    effectView(effectViewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    for (i = 0; i < 6; ++i) {
        ScreenPoint v[4];
        POSITION_SINM();
        v[0].x = -0.5f;
        v[1].x = 0.5f;
        v[2].x = -0.5f;
        v[3].x = 0.5f;
        v[0].y = -0.5f;
        v[1].y = -0.5f;
        v[2].y = 0.5f;
        v[3].y = 0.5f;
        v[0].z = 0;
        v[1].z = 0;
        v[2].z = 0;
        v[3].z = 0;
        COLOR_SINM();
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(effectViewIndex, point))
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>)));
        appendEffectFloat(point.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_SOLID_VERTEX);
        endEffect();
    }
}
