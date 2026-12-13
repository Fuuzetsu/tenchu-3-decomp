#include "packet_api.h"
#include "title.h"

void updateStartPrompt(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    SpritePacket *part = &current->sprites[0];
    if (*current->choice || current->menu->display < 0) {
        destroyTask(current);
        return;
    }
    if (current->menu->hidden)
        return;
    if (current->menu->display == 3 && current->menu->display != current->display) {
        current->alpha = 1.2f;
        current->brightness = 1;
        current->phase = 3;
        current->alternate = drawTitleLettering;
    }
    current->display = current->menu->display;
    switch (current->phase) {
    case 0:
        buildSprite(part, &japaneseTitleArt[18]);
        prepareSprite(part, 2);
        current->alpha = 0;
        current->brightness = 1;
        current->alternate = drawTitleLettering;
        ++current->phase;
        break;
    case 1:
        current->alpha += .015f;
        if (current->alpha > .6f) {
            current->alpha = .6f;
            current->brightening = 0;
            ++current->phase;
        }
        break;
    case 2:
        if (current->brightening) {
            current->brightness += .03f;
            if (current->brightness > 1) {
                current->brightness = 1;
                current->brightening = 0;
            }
        } else {
            current->brightness -= .12f;
            if (current->brightness < 0) {
                current->brightness = 0;
                current->brightening = 1;
            }
        }
        break;
    case 3:
        current->alpha -= .03f;
        if (current->alpha < 0) {
            destroyTask(current);
            return;
        }
        break;
    }
    drawStartPrompt(data);
}

void drawStartPrompt(void *data)
{
    TitleLayer *current = (TitleLayer *)data;
    SpritePacket *part = &current->sprites[0];
    int c;
    if (current->menu->hidden)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    c = truncateFloat(current->brightness * 128);
    part->rgba = (truncateFloat(current->alpha * 128) << 24) | (c << 16) | (c << 8) | 96;
    packetCursor = setPacketTexture(packetCursor, part->texture);
    packetCursor = submitSprite(packetCursor, part);
    packetCursor = packetState(packetCursor, 0);
}
