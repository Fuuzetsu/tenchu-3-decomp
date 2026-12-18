#include "online_lobby.h"
#include "draw_queue.h"
#include "linkage.h"
#include "packet_api.h"

extern "C" float cosf(float angle);
extern "C" float sinf(float angle);

DATA_SECTION float lobbySpinAngle = 0;
DATA_SECTION int lobbySpinner = 0;

void drawLobbySpinner(int enabled)
{
    if (!enabled)
        return;

    float radius, centerY;
    TexturedPoint v[4];
    float centerX;
    unsigned shade;
    radius = 100;
    centerX = 320;
    centerY = 240;
    shade = 0x80808080;
    shade += (unsigned)(int)(cosf(lobbySpinAngle * 0.017452778f) * 64) << 24;
    shade += (unsigned)(int)(cosf(lobbySpinAngle * 0.017452778f) * 64) << 16;
    shade += (unsigned)(int)(cosf(lobbySpinAngle * 0.017452778f) * 64) << 8;
    shade += (int)(cosf(lobbySpinAngle * 0.017452778f) * 64);

    v[0].x = cosf((lobbySpinAngle + 0) * 0.017452778f) * radius + centerX;
    v[0].y = sinf((lobbySpinAngle + 0) * 0.017452778f) * radius + centerY;
    v[1].x = cosf((lobbySpinAngle + 90) * 0.017452778f) * radius + centerX;
    v[1].y = sinf((lobbySpinAngle + 90) * 0.017452778f) * radius + centerY;
    v[3].x = cosf((lobbySpinAngle + 180) * 0.017452778f) * radius + centerX;
    v[3].y = sinf((lobbySpinAngle + 180) * 0.017452778f) * radius + centerY;
    v[2].x = cosf((lobbySpinAngle + 270) * 0.017452778f) * radius + centerX;
    v[2].y = sinf((lobbySpinAngle + 270) * 0.017452778f) * radius + centerY;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.111111104f;
    v[0].u = v[2].u = 0;
    v[1].u = v[3].u = 112.0f / 255;
    v[0].v = v[1].v = 130.0f / 256;
    v[2].v = v[3].v = 240.0f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = shade;
    setPacketBlend(packetCursor, PacketTranslucent);
    setPacketTexture(packetCursor, 8);
    drawQueue.screenSprite(v);
    lobbySpinAngle += 1;
}
