#pragma once

#include "health_display.h"
#include "packet_api.h"

struct StageHud : Task {
    unsigned char unknown20[9];
    signed char closing;
    unsigned char unknown2a[8];
    unsigned short player;
};

struct HealthDisplay : Task {
    unsigned short phase, index, other, added;
    StageHud *owner;
    int width, player;
    SpritePacket sprite;
};

struct FundsDisplay : Task {
    unsigned short phase, amount;
    StageHud *owner;
    SpritePacket sprite;
};

struct HudRegion {
    int left, top, right, bottom;
};

extern HudRegion healthDigits[10], fundsDigits[10], fundsIcon;
void drawHealthNumber(SpritePacket *sprite, int x, int y, int value, int style);
void drawFundsNumber(SpritePacket *sprite, int x, int y, int value);
void updateFundsDisplay(void *task);
void updateHealthDisplay(void *task);
void redrawHealthDisplay(void *task);
void drawHealthBars(HealthDisplay *display, int redraw);
