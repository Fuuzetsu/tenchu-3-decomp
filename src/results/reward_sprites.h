#pragma once

// Item icons occupy 32-pixel cells while count glyphs use a 19-pixel pitch.
#define PLACE_ITEM_ICON(tile, xPos, yPos, id) \
    (tile)->corners[0].x = ((xPos) + 1728) << 4; \
    (tile)->corners[0].y = (((yPos) >> 1) + 1936) << 4; \
    (tile)->corners[1].x = (tile)->corners[0].x + (32 << 4); \
    (tile)->corners[1].y = (tile)->corners[0].y + (32 << 3); \
    (tile)->corners[0].z = 0xfffc00; \
    (tile)->uv[0].u = (itemIcons[id].column << 5) << 4; \
    (tile)->uv[1].u = (tile)->uv[0].u + (32 << 4); \
    (tile)->uv[0].v = (itemIcons[id].row << 5) << 4; \
    (tile)->uv[1].v = (tile)->uv[0].v + (32 << 4)

#define ITEM_COUNT_U(tile, digit) \
    (tile)->uv[0].u = (((digit) * 19) << 4) + 8; \
    (tile)->uv[1].u = (tile)->uv[0].u + (18 << 4)

#define ITEM_COUNT_V(tile) \
    (tile)->uv[0].v = (209 << 4) + 8; \
    (tile)->uv[1].v = (227 << 4) + 8

#define SELECT_REWARD_PAGES(screenPtr, index) \
    selectResultTexture((screenPtr)->slots[useDefaultRegionLayout() ? 0 : 1], 1); \
    selectResultTexture((screenPtr)->slots[4], 1); \
    selectResultTexture((screenPtr)->slots[5], 1); \
    if ((screenPtr)->masterItem) { \
        for (index = 6; index <= 8; ++index) \
            selectResultTexture((screenPtr)->slots[index], 1); \
    }

#define SHOW_REWARD_TILE(tile) \
    packetCursor = clearPacketTexture(packetCursor); \
    packetCursor = setPacketTexture(packetCursor, (tile)->texture); \
    packetCursor = submitSprite(packetCursor, tile)
