#include "lobby_display.h"
#include "debug_text.h"
#include "session_join.h"
#include "linkage.h"

DATA_SECTION DialogBox lobbyDialogs[6] = {};

void openLobbyDialog(int layout, int slot)
{
    openDialog(&lobbyDialogs[slot], &lobbyDialogLayouts[layout], 0xffffff, 10);
}

int drawLobbyDialog(int slot)
{
    return drawDialog(&lobbyDialogs[slot]);
}

int buildLobbyNumber(SpritePacket *out, int value, int x, int y)
{
    int digit = value;
    int count = 0;
    if (value > 999999)
        value = 999999;
    while (1) {
        digit = value % 10;
        buildSprite(out, &lobbyDigits[digit]);
        out->corners[0].x += x << 4;
        out->corners[1].x += x << 4;
        out->corners[0].y += y << 4;
        out->corners[1].y += y << 4;
        ++out;
        x -= 16;
        ++count;
        value /= 10;
        if (!value)
            break;
    }
    return count;
}

int buildSmallLobbyNumber(SpritePacket *out, int value, int x, int y, unsigned color)
{
    int valueDigit = value;
    int digits = 0;
    int base = 0;
    if (value > 999999)
        value = 999999;
    if (color == 0x80808080)
        base = 10;
    while (1) {
        x -= 8;
        valueDigit = value % 10;
        buildSprite(out, &lobbyDigits[base + valueDigit]);
        out->corners[0].x = (x + 1728) << 4;
        out->corners[1].x = out->corners[0].x + (8 << 4);
        out->corners[0].y = (y + 1936) << 4;
        out->corners[1].y = out->corners[0].y + (12 << 4);
        out->rgba = color;
        ++out;
        ++digits;
        value /= 10;
        if (!value)
            break;
    }
    return digits;
}

void drawSessionName(int x, int y, unsigned depth, int size, unsigned color, int host)
{
    if (host)
        drawTextAtDepth(x, y / 2, depth, hostName, size, color);
    else
        drawTextAtDepth(x, y / 2, depth, guestName, size, color);
}

DATA_SECTION SpriteLayout lobbyDialogLayouts[10] = {
    {64, 116, 0xffffff, 0, 0, 512, 176, 264, 0x80808080, 0x40},
    {160, 80, 0xffffff, 0, 0, 320, 352, 264, 0x80808080, 0x40},
    {160, 80, 0xffffff, 0, 0, 416, 352, 264, 0x80808080, 0x40},
    {112, 144, 0xffffff, 0, 0, 416, 240, 264, 0x80808080, 0x40},
    {112, 112, 0xffffff, 0, 0, 416, 304, 264, 0x80808080, 0x40},
    {112, 160, 0xffffff, 0, 0, 416, 144, 264, 0x80808080, 0x40},
    {112, 176, 0xffffff, 0, 0, 416, 128, 264, 0x80808080, 0x40},
    {96, 144, 0xffffff, 0, 0, 448, 240, 264, 0x80808080, 0x40},
    {160, 84, 0xffffff, 0, 0, 304, 256, 264, 0x80808080, 0x40},
    {80, 84, 0xffffff, 0, 0, 480, 256, 264, 0x80808080, 0x40},
};

DATA_SECTION SpriteLayout lobbyDigits[20] = {
    {0, 0, 0xffffff, 0, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 16, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 32, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 48, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 64, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 80, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 96, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 112, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 128, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 144, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 160, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 176, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 192, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 208, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 224, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 240, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 256, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 272, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 288, 150, 16, 24, 262, 0x80808080, 0x40},
    {0, 0, 0xffffff, 304, 150, 16, 24, 262, 0x80808080, 0x40},
};
