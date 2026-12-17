#include "puppet.h"
#include "effect_render.h"
#include "effect_vertices.h"

void drawPuppetView(PuppetEffect *effect, int screen)
{
    ApiMatrix camera, matrix;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(screen, &camera);
    apiInverse(&matrix, 0, &camera);
    matrix.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 128.5f / 256;
    v[1].u = v[3].u = 159.5f / 256;
    v[0].v = v[1].v = 96.5f / 256;
    v[2].v = v[3].v = 127.5f / 256;
    for (i = 0; i < 8; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        matrix.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        matrix.rows[3].y = -effect->position[i].y;
        matrix.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        v[0].x = -effect->size[i];
        v[0].y = -effect->size[i];
        v[1].x = FLOAT_COMPONENT(effect->size[i]);
        v[1].y = -effect->size[i];
        v[2].x = -effect->size[i];
        v[2].y = FLOAT_COMPONENT(effect->size[i]);
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[3].y = FLOAT_COMPONENT(effect->size[i]);
        if (effect->green == 1)
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0x4e9450;
        else
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0x514b47;
        v[1].color = v[2].color = v[3].color = v[0].color;
        apiTransform4(&point, &point, &matrix);
        apiTransform4(&point, &point, &camera);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&matrix);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}

void drawHandleView(PuppetHandle *effect, int screen)
{
    ApiMatrix view, world;
    ApiVector4 point(0, 0, 0, 1);
    float bottomSize, top, radius, left;
    TexturedPoint v[4];
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[1].u = 0.5f / 256;
    v[2].u = v[3].u = 111.5f / 256;
    v[0].v = v[2].v = 128.5f / 256;
    v[1].v = v[3].v = 239.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color =
        (unsigned(effect->alpha) << 24) | 0x808080;
    world.rows[3].x = FLOAT_COMPONENT(effect->position.x);
    world.rows[3].y = -effect->position.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->position.z);

    left = effect->size * 8 / 10;
    radius = FLOAT_COMPONENT(effect->size);
    top = effect->size * 9 / 10;
    bottomSize = effect->size * 11 / 10;
    v[0].x = -left;
    v[0].y = -top;
    v[1].x = FLOAT_COMPONENT(radius);
    v[1].y = -bottomSize;
    v[2].x = -left;
    v[2].y = FLOAT_COMPONENT(top);
    v[3].x = FLOAT_COMPONENT(radius);
    v[3].y = FLOAT_COMPONENT(bottomSize);
    apiTransform4(&point, &point, &world);
    apiTransform4(&point, &point, &view);
    if (rejectEffect(screen, point))
        return;

#define DRAW_HANDLE() \
    beginEffect(screen); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(8); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()
    DRAW_HANDLE();

    // Mirror the outline but keep the same texture orientation.
    v[0].x = -radius;
    v[0].y = -bottomSize;
    v[1].x = FLOAT_COMPONENT(left);
    v[1].y = -top;
    v[2].x = -radius;
    v[2].y = FLOAT_COMPONENT(bottomSize);
    v[3].x = FLOAT_COMPONENT(left);
    v[3].y = FLOAT_COMPONENT(top);
    DRAW_HANDLE();
#undef DRAW_HANDLE
}
