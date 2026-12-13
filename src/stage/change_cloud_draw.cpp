#include "change_effect.h"
#include "cloud_quad.h"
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
        CLOUD_CORNERS();
        APPEND_CLOUD(0x828278);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
