#include "wire_effect.h"
#include "cloud_quad.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"

void drawWireCloud(void *data)
{
    WireCloud *emitter = (WireCloud *)data;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderWireCloud(emitter, screen);
}

void renderWireCloud(WireCloud *cloud, int screen)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int i, drawn;
    TexturedPoint fog[4];
    for (i = 0; i < 20; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center.x /= 20;
    center.y /= 20;
    center.z /= 20;
    center.w = 1;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    fog[0].u = fog[2].u = 96.5f / 256;
    fog[1].u = fog[3].u = 127.5f / 256;
    fog[0].v = fog[1].v = 32.5f / 256;
    fog[2].v = fog[3].v = 63.5f / 256;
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
        if (!cloud->phase[i])
            continue;
        if (!cloud->life[i])
            continue;
        CLOUD_CORNERS();
        fog[0].color = fog[1].color = fog[2].color = fog[3].color =
            (unsigned(cloud->alpha[i]) << 24) | 0x282820;
        APPEND_WORLD_VERTEX(fog[0]);
        APPEND_WORLD_VERTEX(fog[1]);
        APPEND_WORLD_VERTEX(fog[3]);
        APPEND_WORLD_VERTEX(fog[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
