#include "effect_render.h"
#include "effect_vertices.h"
#include "stage.h"
#include "stage_rain.h"

void renderStageMist(StageMist *mist)
{
    int count = 48;
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    if (currentStage == 5) {
        switch (weatherRegion(5, &mist->center)) {
        case 2: case 4:
            count /= 2;
        }
    }
    for (int i = 0; i < count; ++i) {
        if (!mist->life[i])
            continue;
        if (!mist->alpha[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(mist->position[i].x);
        world.rows[3].y = -mist->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(mist->position[i].z);
        v[0].x = v[2].x = -mist->radius[i];
        v[1].x = v[3].x = FLOAT_COMPONENT(mist->radius[i]);
        v[0].y = v[1].y = -mist->radius[i];
        v[2].y = v[3].y = FLOAT_COMPONENT(mist->radius[i]);
        v[0].z = v[1].z = v[2].z = v[3].z = 0;
        v[0].u = v[2].u = (mist->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        if (currentStage == 7)
            v[0].color = (unsigned(mist->alpha[i] / 2) << 24) | 0x5a5046;
        else
            v[0].color = (unsigned(mist->alpha[i] / 2) << 24) | 0x32281e;
        v[1].color = v[2].color = v[3].color = v[0].color;
        point = ApiVector4(0, 0, 0, 1);
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &camera);
        if (rejectEffect(0, point))
            continue;
        beginEffect(0);
        if (currentStage == 7)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
