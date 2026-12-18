#include "audio.h"
#include "packet_api.h"
#include "title.h"

void updateTitleFlash(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    int i, step;
    SpritePacket *s;
    SpriteLayout *layout;
    if (*current->choice || current->menu->display) {
        destroyTask(current);
        return;
    }
    if (current->menu->hidden)
        return;
    switch (current->phase) {
    case 0:
        for (i = 0; i < 2; ++i) {
            s = &current->sprites[i];
            buildSprite(s, &japaneseTitleArt[i + 2]);
            prepareSprite(s, 2);
        }
        current->alpha = .5f;
        current->offset = 0;
        playChannelEffect(46, 2, 0x3fff, 0x3fff);
        current->alternate = drawTitleFlash;
        ++current->phase;
        // Fall through.
    case 1:
        s = &current->sprites[0];
        layout = &japaneseTitleArt[2];
        step = truncateFloat(s->width * current->offset);
        s->corners[1].x = s->corners[0].x + step;
        s->uv[1].u = (short)(s->uv[0].u + step);
        current->offset += .13f;
        if (current->offset > 1) {
            current->offset = 1;
            buildSprite(s, layout);
            prepareSprite(s, 2);
        }
        s = &current->sprites[1];
        s->corners[0].x += 84 << 4;
        s->corners[1].x += 84 << 4;
        if (s->corners[0].x > (1728 + 640) << 4)
            ++current->phase;
        break;
    case 2:
        current->alpha -= .03f;
        if (current->alpha < 0) {
            current->alpha = 0;
            destroyTask(current);
            return;
        }
        break;
    }
    drawTitleFlash(data);
}

void drawTitleFlash(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    SpritePacket *part;
    if (current->menu->hidden)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    part = &current->sprites[0];
    part->rgba = (truncateFloat(current->alpha * 128) << 24) | 0x808080;
    packetCursor = setPacketTexture(packetCursor, part->texture);
    packetCursor = submitSprite(packetCursor, part);
    packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    part = &current->sprites[1];
    packetCursor = setPacketTexture(packetCursor, part->texture);
    packetCursor = submitSprite(packetCursor, part);
    packetCursor = packetState(packetCursor, 0);
}
