#include "stage_hud.h"
#include "screen.h"
#include "stealth_gauge.h"

void updateHealthDisplay(void *task)
{
    HealthDisplay *display = (HealthDisplay *)task;
    if (display->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    switch (display->phase) {
    case 0:
        display->sprite.flags = 0x118;
        display->sprite.flags |= EnableBlend;
        display->sprite.corners[0].z = 0xfffffe;
        ++display->phase;
    }
    drawHealthBars(display, 0);
    if (gameFlags & SplitScreen) {
        if (display->player)
            pendingHealth.count = 0;
    } else {
        pendingHealth.count = 0;
    }
}

void redrawHealthDisplay(void *task)
{
    drawHealthBars((HealthDisplay *)task, 1);
}

void updateFundsDisplay(void *task)
{
    FundsDisplay *display = (FundsDisplay *)task;
    if (display->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    switch (display->phase) {
    case 0:
        display->sprite.flags = 0x158;
        display->sprite.rgba = 0x80808080;
        display->amount = (unsigned short)playerActors[0]->collectedFunds;
        ++display->phase;
    }
    display->sprite.corners[0].x = 0x7880;
    display->sprite.corners[1].x = 0x7b80;
    display->sprite.corners[0].y = 0x84c0;
    display->sprite.corners[1].y = 0x8640;
    prepareSprite(&display->sprite, 2);
    display->sprite.uv[0].u = (short)itemRegions[FundsTile].left;
    display->sprite.uv[0].v = (short)itemRegions[FundsTile].top;
    display->sprite.uv[1].u = (short)itemRegions[FundsTile].right;
    display->sprite.uv[1].v = (short)itemRegions[FundsTile].bottom;
    if (!(gameFlags & GamePaused)) {
        if (display->amount < (short)playerActors[0]->collectedFunds)
            display->amount += 5;
        if (display->amount >= (short)playerActors[0]->collectedFunds)
            display->amount = (unsigned short)playerActors[0]->collectedFunds;
    }
    if (showStageOverlay()) {
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = packetStatePair(packetCursor, 0, 1);
        packetCursor = setPacketTexture(packetCursor, 3);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, &display->sprite);
        drawFundsNumber(&display->sprite, 248, 196, display->amount);
        packetCursor = packetStatePair(packetCursor, 1, 1);
        packetCursor = packetState(packetCursor, 1);
    }
}
