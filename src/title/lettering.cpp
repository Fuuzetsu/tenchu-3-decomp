#include "packet_api.h"
#include "title.h"

#define BUILD_LETTERING() \
    for (i = 0; i < 2; ++i) { \
        s = &current->sprites[i]; \
        buildSprite(s, &japaneseTitleArt[i + 16]); \
        prepareSprite(s, 2); \
    }

void updateTitleLettering(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    int i, step;
    SpritePacket *s;
    SpriteLayout *layout;
    if (*current->choice || current->menu->display < 0) {
        destroyTask(current);
        return;
    }
    if (current->menu->hidden)
        return;
    if (current->menu->display == 3 && current->menu->display != current->display) {
        BUILD_LETTERING();
        current->alpha = 1;
        current->brightness = 0;
        current->alternate = drawTitleLettering;
        current->phase = 4;
    }
    current->display = current->menu->display;
    switch (current->phase) {
    case 0:
        BUILD_LETTERING();
        current->brightness = 1;
        current->alpha = 0;
        current->alternate = drawTitleLettering;
        ++current->phase;
        // Fall through.
    case 1:
        s = &current->sprites[1];
        layout = &japaneseTitleArt[17];
        step = truncateFloat(s->width * current->alpha);
        s->corners[1].x = s->corners[0].x + step;
        s->uv[1].u = (short)(s->uv[0].u + step);
        current->alpha += .08f;
        if (current->alpha > 1) {
            current->alpha = 1;
            buildSprite(s, layout);
            prepareSprite(s, 2);
            current->delay = 30;
            ++current->phase;
        }
        break;
    case 2:
        --current->delay;
        if (current->delay <= 0)
            ++current->phase;
        break;
    case 3:
        current->brightness -= .03f;
        if (current->brightness < 0) {
            current->brightness = 0;
            ++current->phase;
        }
        break;
    }
    drawTitleLettering(data);
}

void drawTitleLettering(void *data)
{
    TitleLayer *back = (TitleLayer *)data;
    int slot;
    SpritePacket *packet;
    if (back->menu->hidden)
        return;
    back->sprites[0].rgba = (truncateFloat(back->alpha * 128) << 24) | 0x808080;
    back->sprites[1].rgba = (truncateFloat(back->brightness * 128) << 24) | 0x808080;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    for (slot = 0; slot < 2; ++slot) {
        packet = &back->sprites[slot];
        packetCursor = setPacketTexture(packetCursor, packet->texture);
        packetCursor = submitSprite(packetCursor, packet);
    }
    packetCursor = packetState(packetCursor, 0);
}

#define BUILD_SHADOW() \
    part = &current->sprites[0]; \
    buildSprite(part, &japaneseTitleArt[32]); \
    part->rgba = 0x80808080; \
    part = &current->sprites[1]; \
    buildSprite(part, &japaneseTitleArt[32])

void updateTitleShadow(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    SpritePacket *part;
    int slot;
    SpriteLayout *src;
    (void)slot;
    if (*current->choice || current->menu->display < 0) {
        destroyTask(current);
        return;
    }
    if (current->menu->hidden)
        return;
    if (current->menu->display == 3 && current->menu->display != current->display) {
        BUILD_SHADOW();
        current->alpha = 1;
        current->brightness = 0;
        current->alternate = drawTitleShadow;
        current->phase = 4;
    }
    current->display = current->menu->display;
    switch (current->phase) {
    case 0:
        BUILD_SHADOW();
        current->brightness = 0;
        current->alpha = 0;
        current->alternate = drawTitleShadow;
        ++current->phase;
        // Fall through.
    case 1:
        part = &current->sprites[1];
        src = &japaneseTitleArt[32];
        current->brightness += .08f;
        current->alpha += .08f;
        if (current->alpha > 1) {
            current->brightness = 1;
            current->alpha = 1;
            buildSprite(part, src);
            current->delay = 30;
            ++current->phase;
        }
        break;
    case 2:
        --current->delay;
        if (current->delay <= 0)
            ++current->phase;
        break;
    case 3:
        current->brightness -= .03f;
        if (current->brightness < 0) {
            current->brightness = 0;
            ++current->phase;
        }
        break;
    }
    drawTitleShadow(data);
}

void drawTitleShadow(void *data)
{
    TitleLayer *back = (TitleLayer *)data;
    int slot;
    SpritePacket *packet;
    if (back->menu->hidden)
        return;
    back->sprites[0].rgba = (truncateFloat(back->alpha * 128) << 24) | 0x808080;
    back->sprites[1].rgba = truncateFloat(back->brightness * 128) << 24;
    setPacketBlend(0, PacketTranslucent);
    for (slot = 0; slot < 2; ++slot) {
        packet = &back->sprites[slot];
        setPacketTexture(0, packet->texture);
        submitSprite(0, packet);
    }
}
