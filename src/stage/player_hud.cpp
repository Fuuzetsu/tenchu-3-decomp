#include "stage_hud.h"
#include "character.h"
#include "controller.h"
#include "enemy.h"
#include "loadout.h"
#include "screen.h"
#include "stealth_gauge.h"

extern "C" int sprintf(char *out, const char *format, ...);

void startPlayerInfo(int player)
{
    nearestEnemyDistance[player] = 100000.0f;
    playerAlert[player] = 0;
    playerStatus[player] = 0;
    StageHud *display = (StageHud *)createTask(updateStageHud, 10, sizeof(StageHud), "INFO");
    if (display) {
        display->phase = 0;
        display->unknown22 = 0;
        display->closing = 0;
        display->unknown2e = 0;
        display->alert = 0;
        display->unknown30 = 0;
        display->player = player;
        display->proximity = 2000.0f;
    }
    setupLoadout(player, 0);
}

#define LOCAL_PLAYER(owner) \
    ((!(owner)->player && isSessionHost()) || ((owner)->player == 1 && !isSessionHost()))

#define FRAME_AT(left, top) \
    frame->sprite.corners[0].x = (left); \
    frame->sprite.corners[0].y = (top); \
    frame->sprite.corners[1].x = (left) + 0xae0; \
    frame->sprite.corners[1].y = (top) + 0x200

#define PLACE_GAUGE(gauge, left, top) \
    if (isSessionConnected()) { \
        if (LOCAL_PLAYER(display)) { \
            gauge->x = left; \
            gauge->y = top; \
        } else { \
            gauge->x = left - 50; \
            gauge->y = top - 50; \
        } \
    } else if (!(gameFlags & SplitScreen)) { \
        gauge->x = left; \
        gauge->y = top; \
    } else if (!display->player) { \
        gauge->x = left; \
        gauge->y = top; \
    } else { \
        gauge->x = left + 320; \
        gauge->y = top; \
    }

void updateStageHud(void *task)
{
    StageHud *display = (StageHud *)task;
    AlertDisplay *alert;
    PlayerGauge *health;
    HudFrame *frame;
    HealthDisplay *targets;

    switch (display->phase) {
    case 0:
        hideOverlay = 0;
        ++display->phase;
    case 1:
        frame = (HudFrame *)createTask(drawHudFrame, 16, sizeof(HudFrame), "G_BODY");
        if (!frame)
            return;
        frame->alternate = drawHudFrame;
        frame->phase = 0;
        frame->owner = display;
        if (isSessionConnected()) {
            if (LOCAL_PLAYER(display)) {
                FRAME_AT(0x6d00, 0x8450);
            } else {
                FRAME_AT(0x6d00, 0x8130);
            }
        } else if (!(gameFlags & SplitScreen)) {
            FRAME_AT(0x6d00, 0x8450);
        } else if (!display->player) {
            FRAME_AT(0x6d00, 0x8450);
        } else {
            FRAME_AT(0x8100, 0x8450);
        }
        prepareSprite(&frame->sprite, 2);

        alert = (AlertDisplay *)createTask(updateAlertDisplay, 23000, sizeof(AlertDisplay), "G1");
        if (!alert)
            return;
        alert->alternate = drawAlertDisplay;
        alert->owner = display;
        alert->alert = 99;
        alert->player = display->player;
        alert->phase = 0;
        PLACE_GAUGE(alert, 48, 197);

        health = (PlayerGauge *)createTask(updatePlayerGauge, 41, sizeof(PlayerGauge), "G_LIFE");
        if (!health)
            return;
        health->alternate = redrawPlayerGauge;
        health->phase = 0;
        health->health = healthAfterChange[display->player];
        health->player = display->player;
        health->owner = display;
        PLACE_GAUGE(health, 92, 193);

        health = (PlayerGauge *)createTask(updateDamageTrail, 36, sizeof(PlayerGauge), "GLIFE2");
        if (!health)
            return;
        health->alternate = redrawDamageTrail;
        health->phase = 0;
        health->health = healthAfterChange[display->player];
        health->player = display->player;
        health->owner = display;
        PLACE_GAUGE(health, 1819, 2129);

        sprintf(debugText, "E_LF%d", display->player);
        targets = (HealthDisplay *)createTask(updateHealthDisplay, display->player + 32,
                                              sizeof(HealthDisplay), debugText);
        if (!targets)
            return;
        targets->alternate = redrawHealthDisplay;
        targets->player = display->player;
        targets->phase = 0;
        targets->owner = display;
        pendingHealth.count = 0;
        healthLists[display->player].count = 0;
        if (missionStats[display->player].character != 100)
            startItemDisplay(display->player, task);
        if (missionStats[0].character == Tesshu && !(gameFlags & SplitScreen)) {
            frame = (FundsDisplay *)createTask(updateFundsDisplay, 16, sizeof(FundsDisplay), "MONEY");
            frame->alternate = updateFundsDisplay;
            frame->phase = 0;
            frame->owner = display;
        }
        ++display->phase;
    case 2:
        if (nearestEnemyDistance[display->player] > 2000.0f)
            display->proximity = 2000.0f;
        // The unconditional copy overrides the preceding cap outside detection range.
        display->proximity = nearestEnemyDistance[display->player];
        if (nearestEnemyDistance[display->player] <= 2000.0f) {
            display->proximity = 100.0f - display->proximity * 0.05f;
            display->alertScale = display->proximity / 100.0f;
            if (display->proximity < 1.0f)
                display->proximity = 1.0f;
            if (display->alertScale < 0.2f)
                display->alertScale = 0.2f;
            display->alert = playerAlert[display->player];
        } else {
            playerAlert[display->player] = 0;
            display->alert = playerAlert[display->player];
        }
        nearestEnemyDistance[display->player] = 100000.0f;
        playerAlert[display->player] = 0;
        if (stageSignals & EndStage) {
            display->closing = 1;
            ++display->phase;
        }
        break;
    case 3:
        destroyTask((Task *)task);
        break;
    }
}

void drawHudFrame(void *task)
{
    HudFrame *frame = (HudFrame *)task;
    if (frame->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    if (isSessionConnected() && !LOCAL_PLAYER(frame->owner))
        return;
    switch (frame->phase) {
    case 0:
        frame->sprite.flags = 0x158;
        frame->sprite.uv[0].u = 0;
        frame->sprite.uv[0].v = 0;
        frame->sprite.uv[1].u = 0xad0;
        frame->sprite.uv[1].v = 0x3f0;
        frame->sprite.rgba = 0x80808080;
    }
    if (showStageOverlay()) {
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = packetStatePair(packetCursor, 0, 0);
        packetCursor = setPacketTexture(packetCursor, 1);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, &frame->sprite);
        packetCursor = packetStatePair(packetCursor, 1, 1);
        packetCursor = packetState(packetCursor, 1);
    }
}
