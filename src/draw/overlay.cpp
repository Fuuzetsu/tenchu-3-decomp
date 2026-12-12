#include "overlay.h"
#include "packet_api.h"

extern int holdFade;

struct PendingOverlays {
    RectPacket fade;
    SpritePacket sprite;
    int hasFade;
    int hasSprite;
};

PendingOverlays pendingOverlays;

void deferFade(const RectPacket *rect)
{
    pendingOverlays.fade = *rect;
    pendingOverlays.hasFade = 1;
}

void submitDeferredFade()
{
    if (!pendingOverlays.hasFade || holdFade)
        return;
    setPacketBlend(packetCursor, 0x44);
    submitRectangle(0, &pendingOverlays.fade);
    pendingOverlays.hasFade = 0;
}

void deferOverlay(const SpritePacket *sprite)
{
    pendingOverlays.sprite = *sprite;
    pendingOverlays.hasSprite = 1;
}

void submitDeferredOverlay()
{
    if (!pendingOverlays.hasSprite)
        return;
    setPacketBlend(packetCursor, 0x44);
    setPacketTexture(0, 5);
    submitSprite(0, &pendingOverlays.sprite);
    pendingOverlays.hasSprite = 0;
}
