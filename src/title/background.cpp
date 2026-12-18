#include "title.h"
#include "packet_api.h"

extern SpritePacket *spriteBuffer;

void updateTitleBackground(void *data)
{
    TitleLayer *back = (TitleLayer *)data;
    int slot;
    SpritePacket *packet;
    if (*back->choice) {
        destroyTask(back);
        return;
    }
    if (back->menu->hidden)
        return;
    switch (back->phase) {
    case 0:
        for (slot = 0; slot < 2; ++slot) {
            packet = &back->sprites[slot];
            buildSprite(packet, &japaneseTitleArt[slot]);
            prepareSprite(packet, 2);
        }
        back->alpha = 1;
        back->brightness = 1;
        back->offset = 0;
        back->alternate = drawTitleBackground;
        ++back->phase;
        // Fall through.
    case 1:
        if (back->menu->display == 3 && back->menu->display != back->display)
            ++back->phase;
        back->display = back->menu->display;
        break;
    case 2:
        back->brightness -= .04f;
        if (back->brightness < 0) {
            back->brightness = 0;
            back->alpha = 0;
            uploadResultPage(back->menu->pages[5], 0);
            ++back->phase;
        }
        break;
    case 3:
        back->brightness += .04f;
        if (back->brightness > 1) {
            back->brightness = 1;
            ++back->phase;
        }
        break;
    }
    drawTitleBackground(data);
    back->offset -= .0005f;
    if (back->offset <= 0)
        back->offset += 1;
}

void drawTitleBackground(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    unsigned color;
    SpritePacket *s;
    TexturedPacket *bg = (TexturedPacket *)spriteBuffer;
    int c;
    if (current->menu->hidden)
        return;
    c = truncateFloat(current->brightness * 128);
    color = (c << 16) | (c << 8) | c;
    bg->position[0].x = bg->position[2].x = 1728 << 4;
    bg->position[1].x = bg->position[3].x = (1728 + 640) << 4;
    bg->position[0].y = bg->position[1].y = 1936 << 4;
    bg->position[2].y = bg->position[3].y = (1936 + 224) << 4;
    bg->position[0].z = bg->position[1].z = bg->position[2].z = bg->position[3].z = 0xfff000;
    bg->st[0].s = bg->st[2].s = 0;
    bg->st[1].s = bg->st[3].s = .625f;
    bg->st[0].t = bg->st[1].t = current->offset;
    bg->st[2].t = bg->st[3].t = current->offset + .875f;
    bg->color[0].q = bg->color[1].q = bg->color[2].q = bg->color[3].q = 1;
    bg->color[0].rgba = bg->color[1].rgba = bg->color[2].rgba = bg->color[3].rgba = color | 0x80000000;
    bg->flags = SmoothShading;
    prepareResultQuad(bg, 4);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = clearPacketTexture(packetCursor);
    if (current->menu->display < 3)
        setPacketTexture(0, 23);
    else
        setPacketTexture(0, 24);
    packetCursor = submitShadedQuad(packetCursor, bg);
    s = &current->sprites[0];
    s->rgba = color | 0x80000000;
    packetCursor = setPacketTexture(packetCursor, s->texture);
    packetCursor = submitSprite(packetCursor, s);
    s = &current->sprites[1];
    s->rgba = (truncateFloat(current->alpha * 128) << 24) | color;
    packetCursor = setPacketTexture(packetCursor, s->texture);
    packetCursor = submitSprite(packetCursor, s);
    packetCursor = packetState(packetCursor, 0);
}
