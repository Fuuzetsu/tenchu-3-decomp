#include "stage_hud.h"
#include "linkage.h"

DATA_SECTION HudRegion fundsIcon = {0xe00, 0x400, 0xff0, 0x600};

#define SMALL_DIGIT(n) {n * 0x130, 0xd00, n * 0x130 + 0x120, 0xe30}
#define LARGE_DIGIT(n) {n * 0xe0, 0xe40, n * 0xe0 + 0xd0, 0xfb0}

DATA_SECTION HudRegion healthDigits[10] = {
    SMALL_DIGIT(0), SMALL_DIGIT(1), SMALL_DIGIT(2), SMALL_DIGIT(3), SMALL_DIGIT(4),
    SMALL_DIGIT(5), SMALL_DIGIT(6), SMALL_DIGIT(7), SMALL_DIGIT(8), SMALL_DIGIT(9)
};

DATA_SECTION HudRegion fundsDigits[10] = {
    LARGE_DIGIT(0), LARGE_DIGIT(1), LARGE_DIGIT(2), LARGE_DIGIT(3), LARGE_DIGIT(4),
    LARGE_DIGIT(5), LARGE_DIGIT(6), LARGE_DIGIT(7), LARGE_DIGIT(8), LARGE_DIGIT(9)
};

#define PLACE_DIGIT(table, digit, width, height)                    \
    sprite->uv[0].u = (short)table[digit].left;                     \
    sprite->uv[0].v = (short)table[digit].top;                      \
    sprite->uv[1].u = (short)table[digit].right;                    \
    sprite->uv[1].v = (short)table[digit].bottom;                   \
    digit = x + column * width + 0x6c0;                            \
    sprite->corners[0].x = digit << 4;                             \
    sprite->corners[1].x = (digit + width) << 4;                   \
    sprite->corners[0].y = (y + 0x790) << 4;                      \
    sprite->corners[1].y = (y + 0x790 + height) << 4

void drawHealthNumber(SpritePacket *sprite, int x, int y, int value, int style)
{
    int column, glyph = 0;
    for (column = 0; column < 3; ++column) {
        if (column != 2) {
            if (!column) {
                glyph = value / 100;
                value -= glyph * 100;
                if (!glyph)
                    continue;
            } else {
                if (!glyph) {
                    glyph = value / 10;
                    if (!glyph)
                        continue;
                } else {
                    glyph = value / 10;
                }
                value -= glyph * 10;
            }
        } else {
            glyph = value;
        }
        switch (style) {
        case 0:
            PLACE_DIGIT(healthDigits, glyph, 11, 6);
            break;
        case 1:
            PLACE_DIGIT(fundsDigits, glyph, 11, 10);
            break;
        default:
            PLACE_DIGIT(fundsDigits, glyph, 14, 10);
        }
        prepareSprite(sprite, 2);
        packetCursor = submitSprite(packetCursor, sprite);
    }
}

void drawFundsNumber(SpritePacket *sprite, int x, int y, int value)
{
    short column, started = 0;
    int divisor = 1000;
    int offset;
    for (column = 0; column < 4; ++column, divisor /= 10) {
        if (!column && !value) {
            column = 3;
            offset = 0;
        } else {
            offset = value / divisor;
            value %= divisor;
            if (!offset && !started)
                continue;
            ++started;
        }
        PLACE_DIGIT(fundsDigits, offset, 14, 10);
        prepareSprite(sprite, 2);
        packetCursor = submitSprite(packetCursor, sprite);
    }
}
