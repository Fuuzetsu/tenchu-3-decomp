#include "results.h"
#include "packet_api.h"

void drawScore(SpritePacket *sprite, int x, int y, short width, short height, int score)
{
    int decimal, digit;
    signed char started = 0;
    int magnitude = score < 0 ? -score : score;
    if (magnitude > 9999)
        magnitude = 9999;

    sprite->uv[0].v = (232 << 4) + 8;
    sprite->uv[1].v = (255 << 4) + 8;
    for (decimal = 1000; decimal > 0; decimal /= 10) {
        digit = magnitude / decimal % 10;
        if (!started) {
            if (digit != 0 || decimal == 1) {
                if (score < 0) {
                    sprite->corners[0].x = (x + 1728) << 4;
                    sprite->corners[0].y = ((y >> 1) + 1936) << 4;
                    sprite->corners[1].x = sprite->corners[0].x + (width << 4);
                    sprite->corners[1].y = sprite->corners[0].y + (height << 3);
                    sprite->uv[0].u = (160 << 4) + 8;
                    sprite->uv[1].u = (172 << 4) + 8;
                    prepareSprite(sprite, 2);
                    packetCursor = submitSprite(packetCursor, sprite);
                }
                started = 1;
                x += width;
            } else {
                x += width;
                continue;
            }
        }
        sprite->corners[0].x = (x + 1728) << 4;
        sprite->corners[0].y = ((y >> 1) + 1936) << 4;
        sprite->corners[1].x = sprite->corners[0].x + (width << 4);
        sprite->corners[1].y = sprite->corners[0].y + (height << 3);
        sprite->uv[0].u = ((digit << 4) << 4) + 8;
        sprite->uv[1].u = sprite->uv[0].u + (12 << 4);
        prepareSprite(sprite, 2);
        packetCursor = submitSprite(packetCursor, sprite);
        x += width;
    }
}

void drawDigit(SpritePacket *sprite, int x, int y, short width, short height, int digit)
{
    if (digit < 0)
        digit = 0;
    if (digit > 9)
        digit = 9;
    sprite->corners[0].x = (x + 1728) << 4;
    sprite->corners[0].y = ((y >> 1) + 1936) << 4;
    sprite->corners[1].x = sprite->corners[0].x + (width << 4);
    sprite->corners[1].y = sprite->corners[0].y + (height << 3);
    sprite->uv[0].u = (((digit << 4) + 66) << 4) + 8;
    sprite->uv[1].u = sprite->uv[0].u + (width << 4) - 16;
    sprite->uv[0].v = (60 << 4) + 8;
    sprite->uv[1].v = (83 << 4) + 8;
    prepareSprite(sprite, 2);
    packetCursor = submitSprite(packetCursor, sprite);
}

void drawMenuDigit(SpritePacket *sprite, int x, int y, int digit)
{
    if (digit < 0)
        digit = 0;
    if (digit > 9)
        digit = 9;
    sprite->corners[0].x = (x + 1728) << 4;
    sprite->corners[0].y = ((y >> 1) + 1936) << 4;
    sprite->corners[1].x = sprite->corners[0].x + (16 << 4);
    sprite->corners[1].y = sprite->corners[0].y + (16 << 3);
    sprite->uv[0].u = ((digit << 4) << 4) + 8;
    sprite->uv[1].u = sprite->uv[0].u + (15 << 4);
    sprite->uv[0].v = (196 << 4) + 8;
    sprite->uv[1].v = (211 << 4) + 8;
    prepareSprite(sprite, 2);
    packetCursor = submitSprite(packetCursor, sprite);
}
