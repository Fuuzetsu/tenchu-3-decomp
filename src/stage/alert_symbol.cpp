#include "stage_hud.h"
#include "projection.h"
#include "settings.h"
#include "view.h"

#define SYMBOL_RECT(radius, height) \
    symbol.position[0].x = symbol.position[2].x = \
        (display->x << 4) + 0x6c00 - (radius); \
    symbol.position[1].x = symbol.position[3].x = \
        (display->x << 4) + 0x6c00 + (radius); \
    symbol.position[0].y = symbol.position[1].y = center + 0x7900 - (height); \
    symbol.position[2].y = symbol.position[3].y = center + 0x7900 + (height)

#define SET_DEPTH() \
    symbol.position[0].z = symbol.position[1].z = \
        symbol.position[2].z = symbol.position[3].z = 0xffffef

#define SET_TILE(left, top, width, height) \
    symbol.uv[0].u = symbol.uv[2].u = left; \
    symbol.uv[1].u = symbol.uv[3].u = symbol.uv[0].u + width; \
    symbol.uv[0].v = symbol.uv[1].v = top; \
    symbol.uv[2].v = symbol.uv[3].v = symbol.uv[0].v + height

#define ALERT_TILE(top) \
    switch (display->alert) { \
    case 1: \
        symbol.uv[0].u = symbol.uv[2].u = 0xd08; \
        break; \
    case 2: \
        switch (gameLanguage) { \
        case Japanese: \
            draw = 0; \
            break; \
        default: \
            symbol.uv[0].u = symbol.uv[2].u = 0xa08; \
            break; \
        } \
        break; \
    case 4: \
        symbol.uv[0].u = symbol.uv[2].u = 0x708; \
        break; \
    default: \
        symbol.uv[0].u = symbol.uv[2].u = 0; \
        draw = 0; \
    } \
    symbol.uv[1].u = symbol.uv[3].u = symbol.uv[0].u + 0x2f0; \
    symbol.uv[0].v = symbol.uv[1].v = top; \
    symbol.uv[2].v = symbol.uv[3].v = symbol.uv[0].v + 0x2f0; \
    symbol.flags = 0x140

void drawAlertSymbol(AlertDisplay *display)
{
    int extent, draw, center;
    TexturedPacket symbol;

    draw = 1;
    center = fixedCoordinate(display->y * viewports[0].scaleY * 2.0f);
    extent = fixedCoordinate(32.0f * viewports[0].scaleY);
    symbol.position[0].x = symbol.position[2].x = ((display->x - 1) << 4) + 0x6a00;
    symbol.position[1].x = symbol.position[3].x = ((display->x - 1) << 4) + 0x6e00;
    symbol.position[0].y = symbol.position[1].y = center + 0x7900 - extent;
    symbol.position[2].y = symbol.position[3].y = center + 0x7900 + extent;
    SET_DEPTH();
    switch (display->alert) {
    case 2:
        switch (gameLanguage) {
        case Japanese:
            draw = 0;
            break;
        default:
            SET_TILE(0xc08, 0xc08, 0x3f0, 0x3f0);
            break;
        }
        break;
    case 4:
        SET_TILE(0xc08, 0xc08, 0x3f0, 0x3f0);
        break;
    default:
        draw = 0;
    }
    if (draw) {
        symbol.flags = 0x140;
        if (display->alert == 1)
            symbol.color[0].rgba = 0x70101010;
        else
            symbol.color[0].rgba = (display->alpha << 24) | 0x101010;
        packetCursor = submitTexturedQuad(packetCursor, &symbol);
    }

    draw = 1;
    extent = fixedCoordinate(display->size * viewports[0].scaleY);
    SYMBOL_RECT(fixedCoordinate(display->size), extent);
    SET_DEPTH();
    ALERT_TILE(0x408);
    if (draw) {
        symbol.color[0].rgba = 0x80202020;
        packetCursor = submitTexturedQuad(packetCursor, &symbol);
        symbol.color[0].rgba = (display->alpha << 24) | display->color;
        packetCursor = submitTexturedQuad(packetCursor, &symbol);
    }

    draw = 1;
    symbol.position[0].x = symbol.position[2].x =
        (display->x << 4) + 0x6c00 - fixedCoordinate(display->size * 0.75f);
    symbol.position[1].x = symbol.position[3].x =
        (display->x << 4) + 0x6c00 + fixedCoordinate(display->size * 0.75f);
    switch (display->alert) {
    case 1:
        symbol.uv[0].u = symbol.uv[2].u = 8;
        break;
    case 2:
        symbol.uv[0].u = symbol.uv[2].u = 0x308;
        break;
    case 4:
        symbol.uv[0].u = symbol.uv[2].u = 0x608;
        break;
    case 8:
        symbol.uv[0].u = symbol.uv[2].u = 0x908;
        break;
    default:
        draw = 0;
    }
    symbol.uv[1].u = symbol.uv[3].u = symbol.uv[0].u + 0x2f0;
    symbol.uv[0].v = symbol.uv[1].v = 0xc08;
    symbol.uv[2].v = symbol.uv[3].v = symbol.uv[0].v + 0x3f0;
    if (draw) {
        symbol.color[0].rgba = 0x80000000;
        packetCursor = submitTexturedQuad(packetCursor, &symbol);
    }
}

void drawAlertGlow(AlertDisplay *display)
{
    int extent, draw, center;
    TexturedPacket symbol;

    draw = 1;
    center = fixedCoordinate(display->y * viewports[0].scaleY * 2.0f);
    extent = fixedCoordinate(display->pulse * 1.5f * viewports[0].scaleY);
    SYMBOL_RECT(fixedCoordinate(display->pulse * 1.5f) / 2, extent / 2);
    SET_DEPTH();
    ALERT_TILE(0x708);
    if (draw) {
        if (display->alert == 1)
            symbol.color[0].rgba = ((display->alpha / 2) << 24) | display->color;
        else
            symbol.color[0].rgba = (display->alpha << 24) | display->color;
        packetCursor = submitTexturedQuad(packetCursor, &symbol);
    }
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    draw = 1;
    SYMBOL_RECT(fixedCoordinate(display->pulse * 1.5f * 0.75f), extent);
    // Only the highest alert keeps the second glow pass enabled.
    switch (display->alert) {
    case 1:
        symbol.uv[0].u = symbol.uv[2].u = 8;
        draw = 0;
        break;
    case 2:
        symbol.uv[0].u = symbol.uv[2].u = 0x308;
        draw = 0;
        break;
    case 4:
        symbol.uv[0].u = symbol.uv[2].u = 0x608;
        draw = 0;
        break;
    case 8:
        symbol.uv[0].u = symbol.uv[2].u = 0x908;
        break;
    default:
        draw = 0;
    }
    symbol.uv[1].u = symbol.uv[3].u = symbol.uv[0].u + 0x2f0;
    symbol.uv[0].v = symbol.uv[1].v = 0xc08;
    symbol.uv[2].v = symbol.uv[3].v = symbol.uv[0].v + 0x3f0;
    if (draw) {
        symbol.color[0].rgba = (display->alpha << 24) | (display->alpha / 2);
        packetCursor = submitTexturedQuad(packetCursor, &symbol);
    }
}
