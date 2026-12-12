#include "effect_render.h"
#include "draw_packets.h"

PacketCursor *appendTrailVertex(PacketCursor *cursor, const Vec4 *position, int u, int v,
                                int *written, void *unused)
{
    TexturedPoint vertex;
    vertex.x = position->x;
    vertex.y = -position->y;
    vertex.z = position->z;
    vertex.color = 0xffffffff;
    vertex.u = u / 256.0f;
    vertex.v = v / 256.0f;
    appendEffectPosition(vertex.x, vertex.y, vertex.z);
    appendEffectWord(vertex.color);
    appendEffectUV(vertex.u, vertex.v);
    *written = 1;
    return 0;
}

void queueTrail(const Vec4 *start, const Vec4 *end)
{
    ApiMatrix world, view;
    float extent;
    int links, step;
    Vec4 pos;
    int written;
    effectView(1, &view);
    apiIdentity(&world);
    beginEffect(1);
    appendEffectWord(EFFECT_ADDRESS(drawTrailStrip));
    appendEffectFloat(0.0f);
    appendEffectWord(0);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    extent = distanceXYZ(start, end);
    links = (int)(extent / 20.0f);
    for (step = 0; step <= links; ++step) {
        interpolateVector(&pos, start, end, (float)step / links);
        if (step % 2)
            appendTrailVertex(0, &pos, 49, 123, &written, 0);
        else
            appendTrailVertex(0, &pos, 73, 123, &written, 0);
    }
    appendEffectWord(step);
    endEffect();
}
