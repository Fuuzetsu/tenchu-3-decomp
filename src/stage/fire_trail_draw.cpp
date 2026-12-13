#include "cloud_quad.h"
#include "cut_quad.h"
#include "fire_effect.h"

void renderFireFlash(FireFlash *flash, int screen)
{
    ApiMatrix view, world;
    ApiVector4 point(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    world.rows[3].x = FLOAT_COMPONENT(flash->position.x);
    world.rows[3].y = -flash->position.y;
    world.rows[3].z = FLOAT_COMPONENT(flash->position.z);
    v[0].x = -flash->size;
    v[1].x = FLOAT_COMPONENT(flash->size);
    v[2].x = -flash->size;
    v[3].x = FLOAT_COMPONENT(flash->size);
    v[0].y = -flash->size;
    v[1].y = -flash->size;
    v[2].y = FLOAT_COMPONENT(flash->size);
    v[3].y = FLOAT_COMPONENT(flash->size);
    v[0].u = v[2].u = 128.0f / 256;
    v[1].u = v[3].u = 191.0f / 256;
    v[0].v = v[1].v = 64.0f / 256;
    v[2].v = v[3].v = 127.0f / 256;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(flash->alpha) << 24) | 0xa0a080;
    QUEUE_EFFECT_QUAD(screen, world, view, point, v, drawTextureQuad<BlendOne>, 6, return);
}

void renderFireTrail(FireTrail *cloud, int screen)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int i, drawn;
    TexturedPoint fog[4];
    for (i = 0; i < 20; ++i) {
        center.x += cloud->points[i].x;
        center.y += -cloud->points[i].y;
        center.z += cloud->points[i].z;
    }
    center /= 20;
    center.w = 1;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    fog[0].v = fog[1].v = 0.5f / 256;
    fog[2].v = fog[3].v = 31.5f / 256;
    apiTransform4(&point, &point, &modelMatrix);
    apiTransform4(&point, &point, &camera);
    if (rejectEffect(screen, point))
        return;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    appendEffectFloat(point.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&modelMatrix);
    for (i = 0, drawn = 0; i < 20; ++i) {
        fog[0].x = cloud->points[i].x - cloud->size[i] - center.x;
        fog[0].y = -cloud->points[i].y - cloud->size[i] - center.y;
        fog[0].z = cloud->points[i].z - center.z;
        fog[1].x = cloud->points[i].x - cloud->size[i] - center.x;
        fog[1].y = -cloud->points[i].y + cloud->size[i] - center.y;
        fog[1].z = cloud->points[i].z - center.z;
        fog[2].x = cloud->points[i].x + cloud->size[i] - center.x;
        fog[2].y = -cloud->points[i].y - cloud->size[i] - center.y;
        fog[2].z = cloud->points[i].z - center.z;
        fog[3].x = cloud->points[i].x + cloud->size[i] - center.x;
        fog[3].y = -cloud->points[i].y + cloud->size[i] - center.y;
        fog[3].z = cloud->points[i].z - center.z;
        APPEND_CLOUD(0x050505);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
