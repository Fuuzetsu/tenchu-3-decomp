#include "draw_queue.h"
#include "effect_queue.h"
#include "packet_api.h"
#include "portrait_flame.h"
#include "screen_capture.h"

#define FLAME_RGB(c) (((c) & 0xff0000) >> 16) | ((c) & 0xff00) | (((c) & 255) << 16)

void drawPortraitParticle(PortraitFlame *flame, int index)
{
    ApiMatrix projection, view, world;
    ApiVector4 point;
    effectProjection(0, &projection);
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    world.rows[3].x = FLOAT_COMPONENT(flame->position[index].x);
    world.rows[3].y = -flame->position[index].y;
    world.rows[3].z = FLOAT_COMPONENT(flame->position[index].z);

    float dx = cosine(flame->angle[index]) * flame->size[index];
    float dy = sine(flame->angle[index]) * flame->size[index];
    TexturedPoint v[4];
    v[0].x = -dx;
    v[0].y = -dy;
    v[1].x = dy;
    v[1].y = -dx;
    v[2].x = -dy;
    v[2].y = dx;
    v[3].x = dx;
    v[3].y = dy;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = (flame->tile[index] * 32.0f + .5f) / 256;
    v[1].u = v[3].u = v[0].u + 31.0f / 256;
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    if (index % 3)
        v[0].color = FLAME_RGB(flame->color) | (unsigned(flame->alpha[index]) << 24);
    else
        v[0].color = FLAME_RGB(flame->color) | 0x0f0f0f | (unsigned(flame->alpha[index]) << 24);
    v[1].color = v[2].color = v[3].color = v[0].color;
    for (int i = 0; i < 4; ++i) {
        point.x = FLOAT_COMPONENT(v[i].x);
        point.y = FLOAT_COMPONENT(v[i].y);
        point.z = FLOAT_COMPONENT(v[i].z);
        point.w = 1;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        apiTransform4(&point, &point, &projection);
        if (point.w != 0) {
            point.x /= point.w;
            point.y /= point.w;
        }
        v[i].x = captureWidth / 4 * point.x + captureWidth / 4;
        v[i].y = -(captureHeight / 2) * point.y + captureHeight / 2;
        v[i].z = 0xffc00 / 150994944.0f;
    }
    setPacketTexture(0, 6);
    if (index < flame->count / 4)
        setPacketBlend(0, PacketTranslucent);
    else
        setPacketBlend(0, PacketAdditive);
    drawQueue.screenSprite(v);
}
