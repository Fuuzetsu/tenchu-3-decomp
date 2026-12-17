#pragma once

#include "health_display.h"
#include "packet_api.h"

struct StageHud : Task {
    unsigned short phase, unknown22;
    unsigned char unknown24[5];
    signed char closing;
    unsigned short cursorMoving, alert, unknown2e, unknown30, player;
    float alertScale, proximity;
    unsigned unknown3c;
    Loadout *bag;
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

// The background frame uses the same allocation but ignores the amount.
typedef FundsDisplay HudFrame;

struct HudRegion {
    int left, top, right, bottom;
};

extern HudRegion healthDigits[10], fundsDigits[10], itemRegions[66];
enum { FundsTile = 57 };
void drawHealthNumber(SpritePacket *sprite, int x, int y, int value, int style);
void drawFundsNumber(SpritePacket *sprite, int x, int y, int value);
void updateFundsDisplay(void *task);
void updateHealthDisplay(void *task);
void redrawHealthDisplay(void *task);
void drawHealthBars(HealthDisplay *display, int redraw);

struct AlertDisplay : Task {
    StageHud *owner;
    unsigned short alert, player;
    int x, y;
    float size, pulse;
    unsigned color;
    unsigned char alpha, unknown3d;
    short frames, phase;
};

struct PlayerGauge : Task {
    unsigned short phase, hidden;
    short flash, fade;
    int x, y;
    StageHud *owner;
    float health;
    int unknown38;
    unsigned short frames, player;
    SpritePacket sprite;
};

extern unsigned char hideOverlay;
void startPlayerInfo(int player);
void updateStageHud(void *task);
void drawHudFrame(void *task);
void updateAlertDisplay(void *task);
void drawAlertDisplay(void *task);
void drawPlayerGauge(PlayerGauge *bar);
void updatePlayerGauge(void *task);
void redrawPlayerGauge(void *task);
void updateDamageTrail(void *task);
void redrawDamageTrail(void *task);
void startItemDisplay(int player, void *task);

enum { AlertSparkCount = 40 };
struct AlertSparks : Task {
    StageHud *owner;
    AlertDisplay *source;
    float x[AlertSparkCount], y[AlertSparkCount];
    float dx[AlertSparkCount], dy[AlertSparkCount];
    float angle[AlertSparkCount], spin[AlertSparkCount], size[AlertSparkCount];
    unsigned char alpha[AlertSparkCount];
    short tile[AlertSparkCount], life[AlertSparkCount], spawned[AlertSparkCount];
    short remaining, phase[AlertSparkCount], ending;
};

void drawAlertSymbol(AlertDisplay *display);
void drawAlertGlow(AlertDisplay *display);
AlertSparks *startAlertSparks(AlertDisplay *display);
void updateAlertSparks(void *task);
void drawAlertSparks(void *task);
void submitAlertSparks(AlertSparks *sparks);
