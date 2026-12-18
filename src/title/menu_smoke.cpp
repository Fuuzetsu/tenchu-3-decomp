#include "game_math.h"
#include "menu_smoke.h"
#include "packet_api.h"
#include "projection.h"

MenuSmoke *startMenuSmoke(int depth)
{
    MenuSmoke *current = (MenuSmoke *)createTask(updateMenuSmoke, 23000, sizeof(MenuSmoke), "seSMK");
    int i;
    if (current) {
        current->alternate = drawMenuSmoke;
        current->group = 3;
        current->depth = depth;
        current->dark = 0;
        for (i = 0; i < 100; ++i) {
            current->angle[i] = 0;
            current->spin[i] = 0;
            current->active[i] = 0;
        }
        current->stop = 0;
    }
    return current;
}

void stopMenuSmoke(MenuSmoke *smoke)
{
    smoke->stop = 1;
}

void updateMenuSmoke(void *data)
{
    MenuSmoke *current = (MenuSmoke *)data;
    int i;
    if (current->stop) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 100; ++i) {
        switch (current->active[i]) {
        case 0:
            current->x[i] = randomUnit() * 640;
            current->y[i] = randomUnit() * 448 + 50;
            current->dx[i] = (randomUnit() + (-.5f)) * .5f;
            current->dy[i] = (randomUnit() + (-1.0f)) * .5f;
            current->angle[i] = (randomUnit() + (-.5f)) * 6.2831853f;
            current->spin[i] = (randomUnit() + (-.5f)) * .05f;
            current->tile[i] = randomBelow(4);
            current->size[i] = randomUnit() * 100 + 150;
            current->fadeIn[i] = randomBelow(60);
            current->alpha[i] = 0;
            ++current->active[i];
            break;
        case 1:
            current->dy[i] -= .01f;
            current->x[i] += current->dx[i];
            current->y[i] += current->dy[i];
            if (current->x[i] < -50 || current->x[i] >= 690)
                current->active[i] = 0;
            if (current->y[i] < -50 || current->y[i] >= 498)
                current->active[i] = 0;
            current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
            current->size[i] += .01f;
            if (current->fadeIn[i]) {
                --current->fadeIn[i];
                ++current->alpha[i];
            } else if (current->alpha[i]) {
                --current->alpha[i];
            } else {
                current->active[i] = 0;
            }
        }
    }
    drawMenuSmoke(data);
}

void drawMenuSmoke(void *data)
{
    MenuSmoke *current = (MenuSmoke *)data;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 6);
    packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    drawMenuWisps(current);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}

void drawMenuWisps(MenuSmoke *smoke)
{
    int radiusY;
    TexturedPacket packet;
    int j, px, centerY, cosPart;
    packet.flags = EnableBlend | FixedUV;
    packet.position[0].z = packet.position[1].z = packet.position[2].z = packet.position[3].z = smoke->depth;
    packet.uv[0].v = packet.uv[1].v = (32 << 4) + 8;
    packet.uv[2].v = packet.uv[3].v = packet.uv[0].v + (31 << 4);
    // As with the selection flames, only half the simulated particles are drawn.
    for (j = 0; j < 50; ++j) {
        if (!smoke->active[j])
            continue;
        px = truncateFloat(smoke->x[j]);
        centerY = truncateFloat(smoke->y[j]) >> 1;
        cosPart = fixedCoordinate(cosine(smoke->angle[j]) * smoke->size[j]);
        radiusY = fixedCoordinate(sine(smoke->angle[j]) * smoke->size[j]);
        packet.position[0].x = ((px + 1728) << 4) - cosPart;
        packet.position[0].y = ((centerY + 1936) << 4) - (radiusY >> 1);
        packet.position[1].x = ((px + 1728) << 4) + radiusY;
        packet.position[1].y = ((centerY + 1936) << 4) - (cosPart >> 1);
        packet.position[2].x = ((px + 1728) << 4) - radiusY;
        packet.position[2].y = ((centerY + 1936) << 4) + (cosPart >> 1);
        packet.position[3].x = ((px + 1728) << 4) + cosPart;
        packet.position[3].y = ((centerY + 1936) << 4) + (radiusY >> 1);
        packet.uv[0].u = packet.uv[2].u = (smoke->tile[j] * 32 << 4) + 8;
        packet.uv[1].u = packet.uv[3].u = packet.uv[0].u + (31 << 4);
        if (smoke->dark == 1)
            packet.color[0].rgba = (unsigned(smoke->alpha[j] / 3) << 24) | 0x0c0c0d;
        else
            packet.color[0].rgba = (unsigned(smoke->alpha[j] / 3) << 24) | 0x3e6478;
        packetCursor = submitTexturedQuad(packetCursor, &packet);
    }
}
