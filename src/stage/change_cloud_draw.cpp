#include "change_effect.h"
#include "effect_render.h"
#include "effect_vertices.h"

void renderChangeCloud(ChangeCloud *cloud, int screen)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int i, drawn;
    TexturedPoint fog[4];
    for (i = 0; i < 30; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center.x /= 30;
    center.y /= 30;
    center.z /= 30;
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
    for (i = 0, drawn = 0; i < 30; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->remaining[i])
            continue;
        fog[0].x = cloud->position[i].x - cloud->size[i] - center.x;
        fog[1].x = cloud->position[i].x - cloud->size[i] - center.x;
        fog[2].x = cloud->position[i].x + cloud->size[i] - center.x;
        fog[3].x = cloud->position[i].x + cloud->size[i] - center.x;
        fog[0].y = -cloud->position[i].y - cloud->size[i] - center.y;
        fog[1].y = -cloud->position[i].y + cloud->size[i] - center.y;
        fog[2].y = -cloud->position[i].y - cloud->size[i] - center.y;
        fog[3].y = -cloud->position[i].y + cloud->size[i] - center.y;
        fog[0].z = cloud->position[i].z - center.z;
        fog[1].z = cloud->position[i].z - center.z;
        fog[2].z = cloud->position[i].z - center.z;
        fog[3].z = cloud->position[i].z - center.z;
        fog[0].u = fog[2].u = (cloud->tile[i] * 32.0f + 0.5f) / 256;
        fog[1].u = fog[3].u = fog[0].u + 31.0f / 256;
        fog[0].color = fog[1].color = fog[2].color = fog[3].color =
            (unsigned(cloud->alpha[i]) << 24) | 0x828278;
        APPEND_WORLD_VERTEX(fog[0]);
        APPEND_WORLD_VERTEX(fog[1]);
        APPEND_WORLD_VERTEX(fog[3]);
        APPEND_WORLD_VERTEX(fog[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
