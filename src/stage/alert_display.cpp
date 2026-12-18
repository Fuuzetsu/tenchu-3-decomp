#include "stage_hud.h"
#include "audio.h"
#include "input.h"
#include "screen.h"
#include "settings.h"
#include "stealth_gauge.h"

void updateAlertDisplay(void *task)
{
    AlertDisplay *display = (AlertDisplay *)task;
    if ((stageSignals & EndStage) || display->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    if (display->owner->alert != display->alert) {
        unsigned short previous = display->alert;
        display->alert = display->owner->alert;
        display->phase = 0;
        switch (gameLanguage) {
        case Japanese:
            if (!(previous & 10) && (display->alert & 10))
                startAlertSparks(display);
            break;
        default:
            if (display->alert & 8)
                startAlertSparks(display);
            break;
        }
    }
    if (!display->alert)
        return;
    if (!showStageOverlay())
        return;

    switch (display->phase) {
    case 0:
        switch (display->alert) {
        case 1:
            display->size = 24.0f * display->owner->alertScale;
            display->pulse = display->size;
            display->color = 0x408040;
            display->frames = 50;
            display->alpha = display->frames << 1;
            break;
        case 2:
            display->size = 24.0f;
            display->pulse = display->size * 1.9f;
            display->color = 0x804080;
            display->frames = 25;
            display->alpha = display->frames << 2;
            break;
        case 4:
            display->size = 24.0f * 1.3f;
            display->pulse = display->size;
            display->color = 0x8080;
            display->frames = 25;
            display->alpha = display->frames << 2;
            playEffect(13, 0);
            vibrate(display->player, 120, 120, 5);
            break;
        default:
            display->size = 24.0f * 1.3f;
            display->pulse = display->size * 2.0f;
            display->frames = 16;
            display->alpha = 128;
            break;
        }
        ++display->phase;
        break;
    case 1:
        switch (display->alert) {
        case 1:
            display->pulse += 0.7f;
            display->alpha = display->frames << 1;
            break;
        case 2:
            display->alpha = display->frames << 2;
            break;
        case 4:
            display->pulse += 1.2f;
            display->alpha = display->frames << 2;
            break;
        default:
            if (display->frames >= 10)
                display->pulse -= 5.4f;
            else if (display->frames >= 5)
                display->pulse += 0.5f;
            else
                display->pulse -= 0.5f;
            if (display->frames > 5)
                display->alpha = 128;
            else
                display->alpha = display->frames * 20;
            break;
        }
        switch (gameLanguage) {
        case Japanese:
            if (display->frames)
                --display->frames;
            else if (!(display->alert & 10))
                display->phase = 0;
            break;
        default:
            if (display->frames)
                --display->frames;
            else if (!(display->alert & 8))
                display->phase = 0;
        }
        break;
    }
    drawAlertDisplay(task);
}

void drawAlertDisplay(void *task)
{
    AlertDisplay *display = (AlertDisplay *)task;
    if (!showStageOverlay())
        return;
    if (!display->phase)
        return;
    if (isSessionConnected() &&
        !((!display->owner->player && isSessionHost()) || (display->owner->player == 1 && !isSessionHost())))
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = setPacketTexture(packetCursor, 1);
    if (!(gameFlags & SplitScreen))
        packetCursor = passPacket(packetCursor, 0);
    else if (!display->player)
        packetCursor = passPacket(packetCursor, 1);
    else
        packetCursor = passPacket(packetCursor, 2);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    drawAlertSymbol(display);
    packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    drawAlertGlow(display);
    if (gameFlags & SplitScreen)
        packetCursor = passPacket(packetCursor, 0);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}
