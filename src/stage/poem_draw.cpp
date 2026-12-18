#include "draw_queue.h"
#include "packet_api.h"
#include "poem.h"

void drawPoem(void *task)
{
    Poem *poem = (Poem *)task;
    renderPoem(poem);
}

#define POEM_COLOR(alpha) ((unsigned((unsigned char)(alpha)) << 24) | 0x808080)

void renderPoem(Poem *poem)
{
    TexturedPoint v[4];
    int i;
    if (poem->layers & PoemEdge) {
        v[0].y = v[1].y = poem->top;
        v[2].y = v[3].y = poem->bottom;
        v[0].z = v[1].z = v[2].z = v[3].z = 0xffffff / 150994944.0f;
        v[0].v = v[1].v = 0;
        v[2].v = v[3].v = 1;
        for (i = 0; i < 5; ++i) {
            v[0].x = v[2].x = poem->edge[i];
            v[1].x = v[3].x = poem->edge[i + 1];
            v[0].u = v[2].u = (v[0].x - 319) / 256;
            v[1].u = v[3].u = (v[1].x - 319) / 256;
            v[0].color = v[2].color = POEM_COLOR(i / 5.0f * 128);
            v[1].color = v[3].color = POEM_COLOR((i + 1) / 5.0f * 128);
            setPacketBlend(packetCursor, PacketTranslucent);
            setPacketTexture(0, 252);
            drawQueue.screenSprite(v);
        }
    }
    if (poem->layers & PoemBody) {
        v[0].x = v[2].x = poem->left;
        v[1].x = v[3].x = poem->right;
        v[0].y = v[1].y = poem->top;
        v[2].y = v[3].y = poem->bottom;
        v[0].z = v[1].z = v[2].z = v[3].z = 0xffffff / 150994944.0f;
        v[0].v = v[1].v = 0;
        v[2].v = v[3].v = 1;
        v[0].u = v[2].u = poem->u;
        v[1].u = v[3].u = 1;
        v[0].color = v[2].color = POEM_COLOR(poem->alpha / 2);
        v[1].color = v[3].color = POEM_COLOR(poem->alpha / 2);
        setPacketBlend(packetCursor, PacketTranslucent);
        setPacketTexture(0, 252);
        drawQueue.screenSprite(v);
    }
}
