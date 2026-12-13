#include "fire_burst.h"
#include "effect_render.h"
#include "effect_vertices.h"

void renderBurstSparks(BurstSparks *sparks, int screen)
{
    ApiMatrix view, world;
    ApiVector4 center, back;
    TexturedPoint points[4];
    int j;
    effectView(screen, &view);
    apiIdentity(&world);
    points[0].u = points[2].u = 0.5f / 256;
    points[1].u = points[3].u = 31.5f / 256;
    points[0].v = points[1].v = 96.5f / 256;
    points[2].v = points[3].v = 127.5f / 256;
    for (j = 0; j < 15; ++j) {
        // The game leaves W untouched. Only X, Y and Z define the streak.
        center.x = FLOAT_COMPONENT(sparks->segment[j].head.x);
        center.y = FLOAT_COMPONENT(sparks->segment[j].head.y);
        center.z = FLOAT_COMPONENT(sparks->segment[j].head.z);
        center.x -= sparks->segment[j].tail.x;
        center.y -= sparks->segment[j].tail.y;
        center.z -= sparks->segment[j].tail.z;
        apiScale4(&center, &center, 8);
        back.x = sparks->segment[j].tail.x - center.x;
        back.y = sparks->segment[j].tail.y - center.y;
        back.z = sparks->segment[j].tail.z - center.z;
        center.x = sparks->segment[j].head.x + center.x;
        center.y = sparks->segment[j].head.y + center.y;
        center.z = sparks->segment[j].head.z + center.z;
        points[0].x = points[2].x = FLOAT_COMPONENT(center.x);
        points[1].x = points[3].x = FLOAT_COMPONENT(back.x);
        points[0].y = -center.y;
        points[3].y = -back.y;
        points[1].y = -back.y - 8;
        points[2].y = -center.y - 8;
        points[0].z = points[1].z = points[2].z = points[3].z = FLOAT_COMPONENT(center.z);
        points[0].color = points[2].color = (unsigned(sparks->alpha[j]) << 24) | 0x807070;
        points[1].color = points[3].color = (unsigned(sparks->alpha[j] / 2) << 24) | 0x806060;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(center.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(points, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
