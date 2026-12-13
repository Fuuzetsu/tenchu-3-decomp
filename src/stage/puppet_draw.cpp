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
