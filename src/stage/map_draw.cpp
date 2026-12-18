#include "mini_map.h"
#include "controller.h"
#include "item_manager.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

// The opening animation expands horizontally in whole pixel steps.
#define HALF_WIDTH(width) (display->slide * (width) / 2 / 10)
#define MAP_LEFT(center, width) ((center) - (HALF_WIDTH(width) << 4))
#define MAP_TOP(height, view) (0x8000 - fixedCoordinate((height) * viewports[view].scaleY))
#define SCALE_Y viewports[display->viewport].scaleY

#define BACKGROUND(center, width, height, view, shift) \
    layer.position[0].x = layer.position[2].x = MAP_LEFT(center, width) + (shift); \
    layer.position[1].x = layer.position[3].x = (center) + (HALF_WIDTH(width) << 4) + (shift); \
    layer.position[0].y = layer.position[1].y = MAP_TOP(height, view); \
    layer.position[2].y = layer.position[3].y = MAP_TOP(height, view) + fixedCoordinate((width) * SCALE_Y)

#define LAYER_DEPTH(depth) \
    layer.position[0].z = layer.position[1].z = layer.position[2].z = layer.position[3].z = depth

void drawMapBackground(MiniMap *display)
{
    TexturedPacket layer;
    if (isSessionConnected()) {
        BACKGROUND(0x8000, 320, 200.0f, 0, 0);
    } else {
        switch (display->viewport) {
        case 0:
            BACKGROUND(0x8000, 320, 200.0f, 0, 0);
            break;
        case 1:
            BACKGROUND(0x7600, 256, 128.0f, 1, 0);
            break;
        case 2:
            BACKGROUND(0x7600, 256, 128.0f, 1, 0x1400);
            break;
        }
    }
    LAYER_DEPTH(0xfffff0);
    layer.uv[0].u = layer.uv[2].u = 8;
    layer.uv[1].u = layer.uv[3].u = 0xff8;
    layer.uv[0].v = layer.uv[1].v = 8;
    layer.uv[2].v = layer.uv[3].v = 0xff8;
    layer.flags = 0x140;
    layer.color[0].rgba = 0x80808080;
    packetCursor = submitTexturedQuad(packetCursor, &layer);
}

#define TILE mapTiles[display->layout][tile]
#define PLACE_TILE(center, width, height, view, shift) \
    layer.position[0].x = layer.position[2].x = MAP_LEFT(center, width) + left + (shift); \
    layer.position[1].x = layer.position[3].x = MAP_LEFT(center, width) + endX + (shift); \
    layer.position[0].y = layer.position[1].y = MAP_TOP(height, view) + truncateFloat(upper * SCALE_Y); \
    layer.position[2].y = layer.position[3].y = MAP_TOP(height, view) + truncateFloat(maxY * SCALE_Y)

void drawMapTile(MiniMap *display, int tile, int dim)
{
    int maxY, endX;
    TexturedPacket layer;
    float xScale, heightScale;
    int left, upper;
    if (isSessionConnected()) {
        xScale = (float)(HALF_WIDTH(320) * 2) / 256.0f;
        heightScale = 1.25f;
    } else if (!display->viewport) {
        xScale = (float)(HALF_WIDTH(320) * 2) / 256.0f;
        heightScale = 1.25f;
    } else {
        xScale = (float)(HALF_WIDTH(256) * 2) / 256.0f;
        heightScale = 1.0f;
    }
    left = fixedCoordinate(TILE.x * xScale);
    upper = fixedCoordinate(TILE.y * heightScale);
    endX = fixedCoordinate((TILE.x + TILE.width) * xScale);
    maxY = fixedCoordinate((TILE.y + TILE.height) * heightScale);
    if (isSessionConnected()) {
        PLACE_TILE(0x8000, 320, 200.0f, 0, 0);
    } else {
        switch (display->viewport) {
        case 0:
            PLACE_TILE(0x8000, 320, 200.0f, 0, 0);
            break;
        case 1:
            PLACE_TILE(0x7600, 256, 128.0f, 1, 0);
            break;
        case 2:
            PLACE_TILE(0x7600, 256, 128.0f, 1, 0x1400);
            break;
        }
    }
    LAYER_DEPTH(0xfffff1);
    layer.uv[0].u = layer.uv[2].u = TILE.u;
    layer.uv[1].u = layer.uv[3].u = layer.uv[0].u + ((TILE.width - 1) << 4);
    layer.uv[0].v = layer.uv[1].v = TILE.v;
    layer.uv[2].v = layer.uv[3].v = layer.uv[0].v + ((TILE.height - 1) << 4);
    layer.flags = 0x140;
    if (dim)
        layer.color[0].rgba = 0x30303030;
    else
        layer.color[0].rgba = 0x80808080;
    packetCursor = submitTexturedQuad(packetCursor, &layer);
}

#define PLACE_ICON(center, width, height, view, shift, radius) \
    layer.position[0].x = layer.position[2].x = MAP_LEFT(center, width) + x - (radius << 4) + shift; \
    layer.position[1].x = layer.position[3].x = MAP_LEFT(center, width) + x + (radius << 4) + shift; \
    layer.position[0].y = layer.position[1].y = MAP_TOP(height, view) + y - fixedCoordinate(radius * SCALE_Y); \
    layer.position[2].y = layer.position[3].y = MAP_TOP(height, view) + y + fixedCoordinate(radius * SCALE_Y)

#define ICON_VIEW(radius) \
    if (isSessionConnected()) { \
        PLACE_ICON(0x8000, 320, 200.0f, 0, 0, radius); \
    } else { \
        switch (display->viewport) { \
        case 0: PLACE_ICON(0x8000, 320, 200.0f, 0, 0, radius); break; \
        case 1: PLACE_ICON(0x7600, 256, 128.0f, 1, 0, radius); break; \
        case 2: PLACE_ICON(0x7600, 256, 128.0f, 1, 0x1400, radius); break; \
        } \
    }

#define ICON_TILE(top) \
    layer.uv[0].u = layer.uv[2].u = 0xe08; \
    layer.uv[1].u = layer.uv[3].u = layer.uv[0].u + 0x1f0; \
    layer.uv[0].v = layer.uv[1].v = top; \
    layer.uv[2].v = layer.uv[3].v = layer.uv[0].v + 0x1f0

#define ITEM_ALPHA ((unsigned)(display->pulse * 2 + 40) << 24)

void drawMapItem(MiniMap *display, int x, int y, int index)
{
    TexturedPacket layer;
    WorldItem *item = display->markers[index];
    selectPacketLayer(1, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 6);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    layer.flags = 0x140;
    ICON_VIEW(8);
    LAYER_DEPTH(0xfffff5);
    if (!isSessionConnected()) {
        switch (item->category) {
        case ItemCodeBase + 13:
            ICON_TILE(0x608);
            layer.color[0].rgba = ITEM_ALPHA |
                (truncateFloat(item->lighting.lightScale.z * 2.0f) << 16) |
                (truncateFloat(item->lighting.lightScale.y * 2.0f) << 8) |
                truncateFloat(item->lighting.lightScale.x * 2.0f);
            break;
        default:
            ICON_TILE(0x408);
            layer.color[0].rgba = ITEM_ALPHA | 0x6c;
        }
    } else {
        ICON_TILE(0x408);
        layer.color[0].rgba = ITEM_ALPHA | 0x6c;
    }
    packetCursor = submitTexturedQuad(packetCursor, &layer);
    packetCursor = packetState(packetCursor, 1);
}

void drawObjectiveIcon(MiniMap *display, int x, int y)
{
    TexturedPacket layer;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 2);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    ICON_VIEW(12);
    LAYER_DEPTH(0xfffff3);
    ICON_TILE(0x208);
    layer.flags = 0x140;
    layer.color[0].rgba = ((unsigned)(display->pulse + 225) << 24) | 0xe1e1eb;
    packetCursor = submitTexturedQuad(packetCursor, &layer);
    packetCursor = packetState(packetCursor, 1);
}

#define PLAYER_ICON(center, width, height, view, shift) \
    arrow.position[0].x = MAP_LEFT(center, width) + shift + x - xOffset * 16; \
    arrow.position[1].x = MAP_LEFT(center, width) + shift + x - yOffset * 16; \
    arrow.position[2].x = MAP_LEFT(center, width) + shift + x + yOffset * 16; \
    arrow.position[3].x = MAP_LEFT(center, width) + shift + x + xOffset * 16; \
    arrow.position[0].y = MAP_TOP(height, view) + y + fixedCoordinate(yOffset * SCALE_Y); \
    arrow.position[1].y = MAP_TOP(height, view) + y - fixedCoordinate(xOffset * SCALE_Y); \
    arrow.position[2].y = MAP_TOP(height, view) + y + fixedCoordinate(xOffset * SCALE_Y); \
    arrow.position[3].y = MAP_TOP(height, view) + y - fixedCoordinate(yOffset * SCALE_Y)

void drawMapPlayer(MiniMap *display, int x, int y, int player)
{
    float heading;
    int yOffset;
    TexturedPacket arrow;
    int xOffset;
    if (isSessionConnected())
        heading = wrapAngle(playerActors[player]->lighting.rotation.y - 0.7853982f);
    else
        heading = wrapAngle(playerActors[player]->viewHeading - 0.7853982f);
    xOffset = truncateFloat(sine(heading) * 16.0f);
    yOffset = truncateFloat(cosine(heading) * 16.0f);
    selectPacketLayer(1, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 6);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    if (isSessionConnected()) {
        PLAYER_ICON(0x8000, 320, 200.0f, 0, 0);
    } else {
        switch (display->viewport) {
        case 0:
            PLAYER_ICON(0x8000, 320, 200.0f, 0, 0);
            break;
        case 1:
            PLAYER_ICON(0x7600, 256, 128.0f, 1, 0);
            break;
        case 2:
            PLAYER_ICON(0x7600, 256, 128.0f, 1, 0x1400);
            break;
        }
    }
    arrow.position[0].z = arrow.position[1].z = arrow.position[2].z = arrow.position[3].z = 0xfffff2;
    arrow.uv[0].u = arrow.uv[2].u = 0xc10;
    arrow.uv[1].u = arrow.uv[3].u = 0xdf0;
    arrow.uv[0].v = arrow.uv[1].v = 0x610;
    arrow.uv[2].v = arrow.uv[3].v = 0x7f0;
    arrow.flags = 0x140;
    arrow.color[0].rgba = 0x80000000;
    packetCursor = submitTexturedQuad(packetCursor, &arrow);

    // Offset the arrow from the shadow by two pixels.
    arrow.position[0].x -= 32;
    arrow.position[0].y -= 16;
    arrow.position[1].x -= 32;
    arrow.position[1].y -= 16;
    arrow.position[2].x -= 32;
    arrow.position[2].y -= 16;
    arrow.position[3].x -= 32;
    arrow.position[3].y -= 16;
    arrow.position[0].z = arrow.position[1].z = arrow.position[2].z = arrow.position[3].z = 0xfffff3;
    if (!player)
        arrow.color[0].rgba = 0x80000000 | (display->pulse + 128);
    else
        arrow.color[0].rgba = 0x80000000 | ((display->pulse + 128) << 16);
    packetCursor = submitTexturedQuad(packetCursor, &arrow);
    packetCursor = packetState(packetCursor, 1);
}
