#include "audio.h"
#include "packet_api.h"
#include "projection.h"
#include "title.h"

void updateTitleGlyph(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    SpritePacket *s = &current->sprites[0];
    short layout = current->index + 4;
    int skip, pad;
    float increment, span, padding;
    if (*current->choice || current->menu->display < 0) {
        destroyTask(current);
        return;
    }
    if (current->menu->hidden)
        return;

    // On Start, snap the three logo glyphs to their final positions.
    if (current->menu->display == 3 && current->menu->display != current->display &&
        current->index <= 2) {
        buildSprite(s, &japaneseTitleArt[layout]);
        skip = (current->index ? current->index == 2 ? 0 : 87 : 64) << 4;
        s->corners[0].x -= skip;
        s->corners[1].x -= skip;
        prepareSprite(s, 2);
        current->alpha = 1;
        current->brightness = .9f;
        current->alternate = drawTitleGlyph;
        current->phase = 20;
    }
    current->display = current->menu->display;
    switch (current->phase) {
    case 0:
        current->alpha = .1f;
        current->brightness = .9f;
        if (!titleReturn) {
            if (current->index <= 2)
                playChannelEffect(63, current->index + 2, 0x3fff, 0x3fff);
            else if (current->index == 11)
                playChannelEffect(47, 2, 0x3fff, 0x3fff);
            else if (current->index & 1)
                playChannelEffect(52, 2, 0x3fff, 0x3fff);
        }
        current->alternate = drawTitleGlyph;
        ++current->phase;
        // Fall through.
    case 1:
        if (current->index > 2) {
            padding = .5f;
            increment = .19f;
        } else {
            padding = 1.3f;
            increment = .1125f;
        }
        buildSprite(s, &japaneseTitleArt[layout]);
        pad = truncateFloat((1 - current->alpha) * padding * s->width);
        s->corners[0].x -= pad;
        s->corners[1].x += pad;
        pad = truncateFloat((1 - current->alpha) * padding * s->height);
        s->corners[0].y -= pad;
        s->corners[1].y += pad;
        prepareSprite(s, 2);
        current->alpha += increment;
        if (current->alpha > 1) {
            current->alpha = 1;
            buildSprite(s, &japaneseTitleArt[layout]);
            prepareSprite(s, 2);
            current->phase = current->index < 2 ? 2 : current->index == 2 ? 10 : 20;
        }
        break;
    case 2:
        if (current->menu->display) {
            current->offset = 0;
            ++current->phase;
        }
        break;
    case 3:
        buildSprite(s, &japaneseTitleArt[layout]);
        s->corners[0].x -= fixedCoordinate(current->offset);
        s->corners[1].x -= fixedCoordinate(current->offset);
        span = current->index ? 87.0f : 64.0f;
        current->offset += span / 11;
        if (current->offset >= span) {
            buildSprite(s, &japaneseTitleArt[layout]);
            s->corners[0].x -= fixedCoordinate(span);
            s->corners[1].x -= fixedCoordinate(span);
            current->phase = 10;
        }
        break;
    case 10:
        if (current->index == 2)
            playChannelEffect(39, 5, 0x3fff, 0x3fff);
        current->brightness = 1.8f;
        ++current->phase;
        // Fall through.
    case 11:
        current->brightness -= .05f;
        if (current->brightness < .9f) {
            current->brightness = .9f;
            current->phase = 20;
        }
        break;
    }
    drawTitleGlyph(data);
}

void drawTitleGlyph(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    SpritePacket *part = &current->sprites[0];
    int c;
    if (current->menu->hidden)
        return;
    c = truncateFloat(current->brightness * 128);
    part->rgba = (truncateFloat(current->alpha * 128) << 24) | (c << 16) | (c << 8) | c;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = setPacketTexture(packetCursor, part->texture);
    packetCursor = submitSprite(packetCursor, part);
    packetCursor = packetState(packetCursor, 0);
}
