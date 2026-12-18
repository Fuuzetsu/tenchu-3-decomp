#include "actor_animation.h"
#include "controller.h"
#include "packet_api.h"
#include "screen.h"

void drawAimMarker(int visible, int valid, int player)
{
    struct {
        TexturedPacket quad;
        int reserved;
        int halfHeight, depth, x, y, halfWidth;
    } s;
    if (player >= 2)
        return;
    if (onlineSessionActive() && isSessionHost() && visible) {
        playerAnimationChanges[player].actorIndex |= 0x40;
        if (valid)
            playerAnimationChanges[player].actorIndex |= 0x20;
    }
    s.halfWidth = 16;
    s.y = 112;
    s.halfHeight = 8;
    s.x = 320;
    if (isSessionConnected()) {
        if (!((player == 0 && isSessionHost()) || (player == 1 && !isSessionHost())))
            return;
        s.x = 320;
    } else if (gameFlags & SplitScreen)
        s.x = player ? 480 : 160;
    else
        s.x = 320;
    s.depth = 0xfffffd;
    if (visible) {
        int submit = 1;
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = packetStatePair(packetCursor, 1, 1);
        packetCursor = setPacketTexture(packetCursor, 2);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);

        s.quad.position[0].x = s.quad.position[2].x = ((s.x - s.halfWidth) << 4) + 0x6c00;
        s.quad.position[1].x = s.quad.position[3].x = ((s.x + s.halfWidth) << 4) + 0x6c00;
        s.quad.position[0].y = s.quad.position[1].y = ((s.y - s.halfHeight) << 4) + 0x7900;
        s.quad.position[2].y = s.quad.position[3].y = ((s.y + s.halfHeight) << 4) + 0x7900;
        s.quad.position[0].z = s.quad.position[1].z =
            s.quad.position[2].z = s.quad.position[3].z = 0xffffef;
        s.quad.uv[0].u = s.quad.uv[2].u = 0xe08;
        s.quad.uv[1].u = s.quad.uv[3].u = s.quad.uv[0].u + 0x200;
        s.quad.uv[0].v = s.quad.uv[1].v = 0x208;
        s.quad.uv[2].v = s.quad.uv[3].v = s.quad.uv[0].v + 0x200;
        if (submit) {
            s.quad.flags = FixedUV | EnableBlend | 0x16;
            s.quad.color[0].rgba = valid ? 0xc6d0d0d0 : 0xc6505050;
            packetCursor = submitTexturedQuad(packetCursor, &s.quad);
        }
        packetCursor = packetState(packetCursor, 0);
    }
}
