#include "clear_conditions.h"
#include "controller.h"
#include "debug_text.h"
#include "enemy.h"
#include "packet_api.h"
#include "screen.h"

extern "C" int sprintf(char *out, const char *format, ...);

struct ObjectiveIcon {
    unsigned color;
    int depth;
    short x, y, width, height;
    short blend, flags;
    short row, column, u, v, tileWidth, tileHeight;
    short texture, state;
};

void drawObjectiveIcon(ObjectiveIcon *icon)
{
    SpritePacket sprite;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, icon->texture);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    if (icon->flags & 2)
        packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    else if (icon->flags & 4)
        packetCursor = setPacketBlend(packetCursor, PacketSubtractSource);
    else
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    sprite.texture = icon->texture;
    sprite.corners[0].x = (icon->x + 1728) << 4;
    sprite.corners[1].x = (icon->x + icon->width + 1728) << 4;
    sprite.corners[0].y = (icon->y + 1936) << 4;
    sprite.corners[1].y = (icon->y + icon->height / 2 + 1936) << 4;
    sprite.corners[0].z = sprite.corners[1].z = icon->depth;
    prepareSprite(&sprite, 2);
    sprite.uv[0].u = (icon->u + icon->column * icon->tileWidth) << 4;
    sprite.uv[1].u = (icon->u + icon->column * icon->tileWidth + icon->tileWidth - 1) << 4;
    sprite.uv[0].v = (icon->v + icon->row * icon->tileHeight) << 4;
    sprite.uv[1].v = (icon->v + icon->row * icon->tileHeight + icon->tileHeight) << 4;
    sprite.rgba = icon->color;
    sprite.flags = 0x118;
    sprite.flags |= icon->blend ? EnableBlend : 0;
    sprite.corners[0].w = sprite.corners[1].w = 1.0f;
    packetCursor = submitSprite(packetCursor, &sprite);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, icon->state);
}

void drawCoopScore(int score, int flash)
{
    if (isSessionConnected()) {
        sprintf(debugText, "%3d", score);
        drawText(500, 15, debugText, 0);
        sprintf(debugText, "%3d", 240);
        drawText(572, 15, debugText, 0);
        drawText(554, 15, "/", 0);
    } else {
        sprintf(debugText, "%3d", score);
        drawText(276, 144, debugText, 0);
        sprintf(debugText, "%3d", 240);
        drawText(348, 144, debugText, 0);
        drawText(330, 144, "/", 0);
    }
}

void drawStage22Status(void *data)
{
    ClearEvent *event = (ClearEvent *)data;
    drawCoopScore(event->coopScore, event->flashTime);
}

#define SHOW_TIME(x, y)                                            \
    sprintf(debugText, "%2d", minute);                            \
    drawColoredText(x, y, debugText, 0, color);                   \
    sprintf(debugText, "%02d", sec);                             \
    drawColoredText(x + 54, y, debugText, 0, color)

#define SHOW_ITEMS(xPos, yPos, textX, textY)                       \
    icon.x = xPos;                                                \
    icon.y = yPos;                                                \
    icon.width = 32;                                              \
    icon.height = 32;                                             \
    icon.depth = 0xfffffe;                                        \
    icon.u = 128;                                                 \
    icon.v = 129;                                                 \
    icon.tileWidth = 32;                                          \
    icon.tileHeight = 32;                                         \
    icon.row = 0;                                                 \
    icon.column = 0;                                              \
    icon.color = 0x80808080;                                      \
    icon.blend = 0;                                               \
    icon.flags = 0;                                               \
    icon.texture = 3;                                             \
    icon.state = 1;                                               \
    drawObjectiveIcon(&icon);                                     \
    combined = first + second;                                       \
    sprintf(debugText, "%d", combined);                             \
    drawText(textX, textY, debugText, 0);                         \
    sprintf(debugText, "%d", 6);                                 \
    drawText(textX + 36, textY, debugText, 0);                    \
    drawText(textX + 18, textY, "/", 0)

void drawCoopItems(int frames, int first, int second, int flash)
{
    int fps = 0, minute = 0, sec = 0;
    unsigned color;
    int combined;
    ObjectiveIcon icon;
    fps = gameFlags & Timing50Hz ? 50 : 60;
    minute = frames / 60 / fps;
    sec = frames / fps % 60;
    if (minute >= 10)
        color = 0x80000080;
    else
        color = 0x80808080;
    setTextMode(0);
    if (isSessionConnected()) {
        SHOW_TIME(500, 15);
        drawColoredText(536, 15, ":", 0, color);
        SHOW_ITEMS(492, 32, 532, 33);
    } else {
        SHOW_TIME(276, 120);
        drawColoredText(312, 120, ":", 0, color);
        SHOW_ITEMS(268, 137, 308, 138);
    }
}

void drawStage23Status(void *data)
{
    ClearEvent *event = (ClearEvent *)data;
    if (event->timeLeft <= 0)
        return;
    drawCoopItems(event->timeLeft, event->firstCount, event->secondCount, event->flashTime);
}

#define SHOW_STOPWATCH(x, y)                                      \
    SHOW_TIME(x, y);                                              \
    sprintf(debugText, "%02d", centis);                          \
    drawColoredText(x + 108, y, debugText, 0, color);              \
    drawColoredText(x + 36, y, ":", 0, color);                   \
    drawColoredText(x + 90, y, ".", 0, color)

void drawCoopStopwatch(int frames)
{
    int rate = 0, minute = 0, sec = 0, centis = 0;
    unsigned color;
    rate = gameFlags & Timing50Hz ? 50 : 60;
    minute = frames / 60 / rate;
    sec = frames / rate % 60;
    centis = frames * 100 / rate % 100;
    if (minute < 1 && sec < 30)
        color = 0x80000080;
    else
        color = 0x80808080;
    setTextMode(0);
    if (isSessionConnected()) {
        SHOW_STOPWATCH(472, 15);
    } else {
        SHOW_STOPWATCH(276, 120);
    }
}

void drawStage20Status(void *data)
{
    ClearEvent *event = (ClearEvent *)data;
    if (event->timeLeft <= 0)
        return;
    drawCoopStopwatch(event->timeLeft);
}
