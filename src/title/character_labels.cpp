#include "character_menu.h"
#include "packet_api.h"
#include "projection.h"
#include "settings.h"
#include "view.h"

void selectResultTexture(int slot, int mode);

void drawSelectionLabels(void *data)
{
    SelectionLabels *current = (SelectionLabels *)data;
    CharacterMenu *owner = current->menu;
    int i;
    SpritePacket *sprite;
    ProjectedPoint projected;
    switch (current->phase) {
    case 0:
        buildSpriteTiles(current->sprites, selectionTiles, 7);
        if (releaseLanguage == Japanese)
            buildSpriteTiles(&current->sprites[1], japaneseNames, 3);
        buildRegionSprite(&current->sprites[0], &selectionHeading, &headingBounds);
        buildRegionSprite(&current->sprites[6], &selectionGlow, &glowBounds);
        for (i = 0; i < 7; ++i) {
            sprite = &current->sprites[i];
            sprite->flags = EnableBlend;
            sprite->rgba = nameColors[i];
        }
        current->alpha = 128;
        current->unknown2e = 0;
        ++current->phase;
        break;
    }
    if (owner->closing) {
        destroyTask(current);
        return;
    }
    for (i = 1; i <= 3; ++i)
        current->sprites[i].rgba = nameColors[i];
    switch (owner->cursor) {
    default:
        i = 1;
        break;
    case 1:
        i = 3;
        break;
    case 2:
        i = 2;
        break;
    }
    current->sprites[i].rgba = selectedColors[i];
    if (owner->visible & ShowNames) {
        setProjection(&primaryView.viewProjection);
        projectPoint(&projected, &headingAnchor);
        current->sprites[0].corners[0].z = projected.z;
        current->sprites[6].corners[0].z = projected.z;
        selectResultTexture(owner->slots[4], 0);
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        for (i = 6; i >= 0; --i) {
            if (i == 3 && current->layout != 1)
                continue;
            sprite = &current->sprites[i];
            packetCursor = setPacketTexture(packetCursor, sprite->texture);
            packetCursor = submitSprite(packetCursor, sprite);
        }
        packetCursor = packetState(packetCursor, 0);
    }
}
