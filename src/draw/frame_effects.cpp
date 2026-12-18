#include "controller.h"
#include "fade.h"
#include "overlay.h"
#include "packet_api.h"
#include "screen.h"
#include "screen_capture.h"

void beginFrameEffects();

void drawFrameEffects()
{
    beginFrameEffects();
    if (screenEffects & (InvertedRamp | FirstRamp | SecondRamp))
        requestedRamp = 1;
    else
        requestedRamp = 0;
    updateGamma();

    if (screenEffects & BlendPreviousFrame)
        enableHistory(128 - (frameBlend >> 2));
    else
        disableHistory();

    if ((missionFlags & 1) && !(missionFlags & 0x100) && !(missionFlags & 0x800))
        drawLetterbox();

    if ((gameFlags & SplitScreen) &&
        (getGameMode() == InMission || getGameMode() == 2 || getGameMode() == 11) &&
        !isSessionConnected() && !pendingOverlays.hasIndicator) {
        RectPacket divider;
        divider.flags = 0;
        divider.corners[0].x = 0x7ff0;
        divider.corners[1].x = 0x8010;
        divider.corners[0].y = 0x7900;
        divider.corners[1].y = 0x8900;
        divider.corners[0].z = divider.corners[1].z = 0xfff000;
        divider.rgba = 0x80000000;
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = submitRectangle(packetCursor, &divider);
    }
    drawFade();
}
