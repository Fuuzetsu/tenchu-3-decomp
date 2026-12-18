#include "controller.h"
#include "fade.h"
#include "linkage.h"
#include "packet_api.h"
#include "pause.h"
#include "screen.h"

DATA_SECTION unsigned pauseBlink = 0;

void drawPauseScreen()
{
    float dimming;
    SpritePacket label;
    if ((gameFlags & PlayerOneConnected) && (bothControllersPresent() || !(gameFlags & SplitScreen)))
        dimming = 1.0f;
    else
        dimming = 1.8f;
    setDimmer(0.3f * dimming);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = passPacket(packetCursor);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = packetStatePair(packetCursor, 0, 0);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    label.flags = EnableBlend;
    label.rgba = 0x80808080;
    if ((pauseBlink & 31) && (pauseBlink & 16)) {
        label.corners[0].x = 0x7800;
        label.corners[1].x = 0x8800;
        label.corners[0].y = 0x7b10;
        label.corners[1].y = 0x7d10;
        label.corners[0].z = 0x4ffffff;
        label.uv[0].u = 8;
        label.uv[1].u = 0xff8;
        label.uv[0].v = 8;
        label.uv[1].v = 0x3f8;
        selectPacketLayer(200, 1);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, 14);
        packetCursor = submitSprite(packetCursor, &label);
    }
    packetCursor = packetState(packetCursor, 1);
    ++pauseBlink;
}
