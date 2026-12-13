#include "results.h"
#include "packet_api.h"
#include "reward_sprites.h"

extern SpritePacket *spriteBuffer;

void drawFunds(int x, int y, short width, short height, int amount)
{
    int decimal, digit;
    signed char started = 0;
    SpritePacket *sprite = spriteBuffer;
    sprite->corners[0].z = 0xffff00;
    sprite->rgba = 0x80808080;
    sprite->flags = EnableBlend;
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 3);
    packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)sprite);
    if (amount < 0)
        amount = 0;
    if (amount > 99999999)
        amount = 99999999;

    for (decimal = 10000000; decimal > 0; decimal /= 10) {
        digit = amount / decimal % 10;
        if (!started) {
            if (digit || decimal == 1) {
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
        ITEM_COUNT_U(sprite, digit);
        ITEM_COUNT_V(sprite);
        prepareSprite(sprite, 2);
        packetCursor = submitSprite(packetCursor, sprite);
        x += width;
    }
    finishPackets(packetCursor);
}
