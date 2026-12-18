#include "dialog.h"
#include "draw_queue.h"
#include "packet_api.h"

void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames)
{
    box->frame = 0;
    box->duration = frames;
    box->depth = depth;
    box->layout = layout;
}

// Each row of the frame is assembled from two 16-pixel caps and a
// stretched center. The three columns occupy the first 48 texels.
#define PANEL(left, right, top, bottom, u0, u1, v0, v1)    \
    v[0].x = v[2].x = (left);                              \
    v[1].x = v[3].x = (right);                             \
    v[0].y = v[1].y = (top);                               \
    v[2].y = v[3].y = (bottom);                            \
    v[0].u = v[2].u = (u0) / 512.0f;                       \
    v[1].u = v[3].u = (u1) / 512.0f;                       \
    v[0].v = v[1].v = (v0) / 256.0f;                       \
    v[2].v = v[3].v = (v1) / 256.0f;                       \
    drawQueue.screenSprite(v)

#define LEFT ((float)box->layout->x)
#define RIGHT (LEFT + (float)box->layout->width)
#define DRAW_ROW(top, bottom, v0, v1)                                       \
    PANEL(LEFT, LEFT + 16.0f, top, bottom, 0, 16, v0, v1);                  \
    PANEL(LEFT + 16.0f, RIGHT - 16.0f, top, bottom, 16, 32, v0, v1);         \
    PANEL(RIGHT - 16.0f, RIGHT, top, bottom, 32, 48, v0, v1)

int drawDialog(DialogBox *box)
{
    int center = box->layout->y + box->layout->height / 2;
    TexturedPoint v[4];
    int half = (int)(box->layout->height * ((float)box->frame / box->duration / 2.0f));
    int band;
    if (half < 16)
        band = half;
    else
        band = 16;

    setPacketTexture(0, ErrorTexture);
    setPacketBlend(0, PacketTranslucent);
    v[0].z = v[1].z = v[2].z = v[3].z = box->depth / 150994944.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80808080;

    DRAW_ROW((float)center - half, (float)center - half + band, 64, 80);
    if (half > 16) {
        DRAW_ROW((float)center - half + 16.0f, (float)center + half - 16.0f, 80, 96);
    }
    DRAW_ROW((float)center + half - band, (float)center + half, 96, 112);

    if (++box->frame > box->duration) {
        box->frame = box->duration;
        return 1;
    }
    return 0;
}
