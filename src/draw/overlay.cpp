#include "overlay.h"
#include "packet_api.h"

extern int holdFade;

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
    setPacketBlend(packetCursor, PacketTranslucent);
    submitRectangle(0, &pendingOverlays.fade);
    pendingOverlays.hasFade = 0;
}

void deferIndicator(const SpritePacket *sprite)
{
    pendingOverlays.indicator = *sprite;
    pendingOverlays.hasIndicator = 1;
}

void submitDeferredIndicator()
{
    if (!pendingOverlays.hasIndicator)
        return;
    setPacketBlend(packetCursor, PacketTranslucent);
    setPacketTexture(0, 5);
    submitSprite(0, &pendingOverlays.indicator);
    pendingOverlays.hasIndicator = 0;
}
