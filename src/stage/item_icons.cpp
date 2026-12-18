#include "hud_frames.h"
#include "character.h"
#include "controller.h"
#include "screen.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);

#define ICON_UV(index) \
    display->sprite.uv[0].u = (short)itemRegions[index].left; \
    display->sprite.uv[0].v = (short)itemRegions[index].top; \
    display->sprite.uv[1].u = (short)itemRegions[index].right; \
    display->sprite.uv[1].v = (short)itemRegions[index].bottom

#define ICON_SIZE(radius) \
    display->sprite.corners[1].x = (radius); \
    display->sprite.corners[0].x = -display->sprite.corners[1].x; \
    display->sprite.corners[0].y = -display->sprite.corners[1].x / 2; \
    display->sprite.corners[1].y = display->sprite.corners[1].x / 2

#define DRAW_ICON(slot) \
    ICON_SIZE(display->bag->slots[slot].radius); \
    display->sprite.corners[0].x += display->x - column * 40 + 0x6c0; \
    display->sprite.corners[1].x += display->x - column * 40 + 0x6c0; \
    display->sprite.corners[0].y += display->y + 0x790; \
    display->sprite.corners[1].y += display->y + 0x790; \
    display->sprite.corners[0].x <<= 4; \
    display->sprite.corners[1].x <<= 4; \
    display->sprite.corners[0].y <<= 4; \
    display->sprite.corners[1].y <<= 4; \
    prepareSprite(&display->sprite, 2); \
    if (display->bag->slots[slot].item == 34) { \
        if (playerActors[display->player]->type->character == Rikimaru) { \
            ICON_UV(display->bag->slots[slot].item); \
        } else { \
            ICON_UV(versusItemTiles[playerActors[display->player]->type->character - 86]); \
        } \
    } else { \
        ICON_UV(display->bag->slots[slot].item); \
    } \
    display->sprite.corners[0].z = 0xffff00; \
    packetCursor = submitSprite(packetCursor, &display->sprite)

#define DRAW_COUNT(slot) \
    if (!(itemDefaults[display->bag->slots[slot].item].flags & Reusable)) \
        drawHealthNumber(&display->sprite, display->x - column * 40 - 11, display->y + 5, \
                         display->bag->slots[slot].count, 0)

void drawCarriedItems(ItemDisplay *display)
{
    int column, cursor, limit;
    limit = display->bag->size;
    if (limit > MaxCarriedTypes)
        limit = MaxCarriedTypes;
    cursor = display->bag->cursor;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    packetCursor = setPacketTexture(packetCursor, display->texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    for (column = 0; column < limit; ++column) {
        if (display->bag->selected == cursor) {
            if (display->shrinkingItem == display->bag->slots[cursor].item) {
                display->bag->slots[cursor].radius = (unsigned char)display->shrink;
                if (display->shrink >= 2)
                    display->shrink -= 2;
                else
                    display->shrink = 0;
            } else if (display->bag->slots[cursor].radius < 24) {
                display->bag->slots[cursor].radius += 2;
            }
        } else {
            display->bag->slots[cursor].radius = 16;
        }
        DRAW_ICON(cursor);
        if (++cursor >= display->bag->size)
            cursor = 0;
    }
    packetCursor = setPacketTexture(packetCursor, 3);
    cursor = display->bag->cursor;
    for (column = 0; column < limit; ++column) {
        DRAW_COUNT(cursor);
        if (++cursor >= display->bag->size)
            cursor = 0;
    }
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

// The host records slots in display order, so the playback array starts at zero.
void drawRecordedItems(ItemDisplay *display)
{
    int column, limit;
    limit = display->bag->size;
    if (limit > MaxCarriedTypes)
        limit = MaxCarriedTypes;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    packetCursor = setPacketTexture(packetCursor, display->texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    for (column = 0; column < limit; ++column) {
        if (display->bag->selected == column) {
            if (display->bag->slots[column].radius < 24)
                display->bag->slots[column].radius += 2;
        } else {
            display->bag->slots[column].radius = 16;
        }
        DRAW_ICON(column);
    }
    packetCursor = setPacketTexture(packetCursor, 3);
    for (column = 0; column < limit; ++column) {
        DRAW_COUNT(column);
    }
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

#define EXTRA_LIST extraItems[display->player]
#define EXTRA_ICON EXTRA_LIST.slots[column]
#define TICK_EXTRA() \
    if (!EXTRA_ICON.count) { \
        EXTRA_ICON.count = 2; \
        --EXTRA_ICON.blink; \
    } else { \
        --EXTRA_ICON.count; \
    }

#define KEEP_ACTIVE_ICONS() \
    for (active.size = column = 0; column < EXTRA_LIST.size; ++column) { \
        if (EXTRA_ICON.blink >= 0) { \
            active.slots[active.size].item = EXTRA_ICON.item; \
            active.slots[active.size].count = EXTRA_ICON.count; \
            active.slots[active.size].blink = EXTRA_ICON.blink; \
            ++active.size; \
        } \
    } \
    memcpy(&EXTRA_LIST, &active, sizeof(ItemList))

#define BEGIN_EXTRA() \
    packetCursor = resetPacketBlend(packetCursor); \
    packetCursor = clearPacketTexture(packetCursor); \
    packetCursor = packetStatePair(packetCursor, 0, 1); \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent); \
    packetCursor = setPacketTexture(packetCursor, display->texture); \
    ICON_SIZE(16)

#define EXTRA_HEIGHT(offset) \
    display->sprite.corners[0].y += display->y + 0x790 + (offset); \
    display->sprite.corners[1].y += display->y + 0x790 + (offset)

#define IS_LOCAL_PLAYER() \
    ((!display->player && isSessionHost()) || (display->player == 1 && !isSessionHost()))

void drawExtraItems(ItemDisplay *display)
{
    int column;
    ItemList active;
    if (!EXTRA_LIST.size)
        return;
    BEGIN_EXTRA();
    if (isSessionConnected()) {
        if (IS_LOCAL_PLAYER()) {
            EXTRA_HEIGHT(-20);
        }
    } else if (!(gameFlags & SplitScreen)) {
        EXTRA_HEIGHT(-20);
    } else {
        EXTRA_HEIGHT(20);
    }
    display->sprite.corners[0].y <<= 4;
    display->sprite.corners[1].y <<= 4;
    prepareSprite(&display->sprite, 2);
    for (column = 0; column < EXTRA_LIST.size; ++column) {
        if (EXTRA_ICON.blink % 2 == 0) {
            display->sprite.corners[0].x += display->x - column * 40 + 0x6c0;
            display->sprite.corners[1].x += display->x - column * 40 + 0x6c0;
            display->sprite.corners[0].x <<= 4;
            display->sprite.corners[1].x <<= 4;
            ICON_UV(EXTRA_ICON.item);
            packetCursor = submitSprite(packetCursor, &display->sprite);
        }
        TICK_EXTRA();
    }
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
    KEEP_ACTIVE_ICONS();
}

void advanceExtraItems(ItemDisplay *display)
{
    int column;
    ItemList active;
    if (!EXTRA_LIST.size)
        return;
    for (column = 0; column < EXTRA_LIST.size; ++column) {
        TICK_EXTRA();
    }
    KEEP_ACTIVE_ICONS();
}

void drawRecordedExtra(ItemDisplay *display)
{
    if (!EXTRA_LIST.size)
        return;
    BEGIN_EXTRA();
    if (IS_LOCAL_PLAYER()) {
        EXTRA_HEIGHT(-20);
    }
    display->sprite.corners[0].y <<= 4;
    display->sprite.corners[1].y <<= 4;
    prepareSprite(&display->sprite, 2);
    display->sprite.corners[0].x += display->x + 0x6c0;
    display->sprite.corners[1].x += display->x + 0x6c0;
    display->sprite.corners[0].x <<= 4;
    display->sprite.corners[1].x <<= 4;
    ICON_UV(EXTRA_LIST.slots[0].item);
    packetCursor = submitSprite(packetCursor, &display->sprite);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}
