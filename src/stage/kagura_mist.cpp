#include "effect_render.h"
#include "effect_vertices.h"
#include "paired_effect.h"
#include "screen.h"

void renderKaguraMist(KaguraWolfEffect *mist)
{
    ApiMatrix world, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int i;
    for (i = 0; i < 56; ++i) {
        center.x += mist->position[i].x;
        center.y += -mist->position[i].y;
        center.z += mist->position[i].z;
    }
    center /= 56;
    center.w = 1;
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].x = FLOAT_COMPONENT(center.x);
    world.rows[3].y = FLOAT_COMPONENT(center.y);
    world.rows[3].z = FLOAT_COMPONENT(center.z);
    world.rows[3].w = 1;
    TexturedPoint v[4];
    v[0].v = v[1].v = 224.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    apiTransform4(&point, &point, &world);
    apiTransform4(&point, &point, &camera);
    if (rejectEffect(0, point))
        return;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    appendEffectFloat(point.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    int drawn;
    for (i = 0, drawn = 0; i < 56; ++i) {
        float radius = (90 - mist->life[i]) * 2.0f + 50;
        v[0].u = v[2].u = (mist->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = (mist->tile[i] * 32 + 31.5f) / 256;
        v[0].x = mist->position[i].x - center.x - radius;
        v[0].y = -mist->position[i].y - center.y - radius;
        v[1].x = mist->position[i].x - center.x + radius;
        v[1].y = -mist->position[i].y - center.y - radius;
        v[2].x = mist->position[i].x - center.x - radius;
        v[2].y = -mist->position[i].y - center.y + radius;
        v[3].x = mist->position[i].x - center.x + radius;
        v[3].y = -mist->position[i].y - center.y + radius;
        v[0].z = v[1].z = v[2].z = v[3].z = mist->position[i].z - center.z;
        int alpha = 60;
        if (mist->life[i] > alpha) {
            int step = alpha / 30;
            alpha = 30 - (mist->life[i] - alpha);
            v[0].color = (unsigned(alpha * step) << 24) | 0x101010;
        } else {
            v[0].color = (unsigned(mist->life[i]) << 24) | 0x101010;
        }
        v[1].color = v[2].color = v[3].color = v[0].color;
        APPEND_WORLD_VERTEX(v[0]);
        APPEND_WORLD_VERTEX(v[1]);
        APPEND_WORLD_VERTEX(v[3]);
        APPEND_WORLD_VERTEX(v[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();

    if (mist->frame < (gameFlags & Timing50Hz ? truncateFloat(460) : 552)) {
        point = ApiVector4(0, 0, 0, 1);
        Vec4 ground;
        jointPosition(&ground, &mist->scene->actors[2]->lighting, 8);
        ground.y = mist->scene->position.y - 5;
        apiIdentity(&world);
        world.rows[3].x = FLOAT_COMPONENT(ground.x);
        world.rows[3].y = -ground.y;
        world.rows[3].z = FLOAT_COMPONENT(ground.z);
        v[0].x = -100;
        v[0].y = 0;
        v[0].z = -100;
        v[1].x = 100;
        v[1].y = 0;
        v[1].z = -100;
        v[2].x = -100;
        v[2].y = 0;
        v[2].z = 100;
        v[3].x = 100;
        v[3].y = 0;
        v[3].z = 100;
        v[0].u = v[2].u = 65.0f / 256;
        v[1].u = v[3].u = 95.0f / 256;
        v[0].v = v[1].v = 97.0f / 256;
        v[2].v = v[3].v = 127.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = 0x20404080;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &camera);
        if (rejectEffect(0, point))
            return;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
