#include "packet_api.h"
#include "projection.h"
#include "stage.h"
#include "stage_moon.h"
#include "view.h"

void createAreaMoon(const Vec4 *offset, int texture, unsigned mask)
{
    Moon *moon = (Moon *)createTask(updateAreaMoon, 20000, sizeof(Moon), "MOON");
    if (moon) {
        moon->phase = 0;
        moon->mask = mask;
        moon->texture = texture;
        copyVector(&moon->offset, offset);
        moon->alternate = updateAreaMoon;
    }
}

void updateAreaMoon(void *task)
{
    Moon *moon = (Moon *)task;
    Matrix4 clip, screen;
    if (stageSignals & EndStage) {
        destroyTask(moon);
        return;
    }
    if (!(activeAreaMask & moon->mask))
        return;
    switch (moon->phase) {
    case 0:
        moon->sprite.flags = 0x158;
        moon->radius = 2370.0f;
        moon->sprite.uv[0].u = 0;
        moon->sprite.uv[0].v = 0;
        moon->sprite.uv[1].u = 0x7f0;
        moon->sprite.uv[1].v = 0x7f0;
        moon->sprite.rgba = 0xff808080;
        ++moon->phase;
    default:
        copyVector(&moon->position, &primaryCamera->eye);
        copyMatrix(&moon->transform, &identity);
        setTranslation(&moon->transform, &moon->position);
        makeScreenProjection(&clip, 500.0f, viewports[0].scaleX, viewports[0].scaleY,
                             viewports[0].centerX, viewports[0].centerY,
                             viewports[0].minDepth, viewports[0].maxDepth,
                             viewports[0].nearPlane, viewports[0].farPlane);
        multiplyMatrices(&screen, &clip, &primaryView.view);
        multiplyMatrices(&moon->transform, &screen, &moon->transform);
        setProjection(&moon->transform);
        copyVector(&moon->position, &primaryCamera->eye);
        addVector(&moon->position, &moon->position, &moon->offset);

        // The integer projection writes its fourth word into the float
        // slot used by the sprite packet. Keep the original branch sense.
        if (projectOutside(&clipMin, &clipMax, (IntVec4 *)&moon->sprite.corners[0], &moon->position)) {
            moon->diameter = fixedCoordinate(moon->radius * 500.0f * moon->sprite.corners[0].w);
            moon->sprite.corners[1].x = (moon->diameter >> 1) + moon->sprite.corners[0].x;
            moon->sprite.corners[0].x -= moon->diameter >> 1;
            moon->sprite.corners[1].y = (moon->diameter >> 2) + moon->sprite.corners[0].y;
            moon->sprite.corners[0].y -= moon->diameter >> 2;
            moon->sprite.corners[1].z = moon->sprite.corners[0].z;
            packetCursor = resetPacketBlend(packetCursor);
            packetCursor = passPacket(packetCursor, 0);
            packetCursor = clearPacketTexture(packetCursor);
            packetCursor = setPacketTexture(packetCursor, moon->texture);
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            packetCursor = packetStatePair(packetCursor, 1, 0);
            packetCursor = passPacket(packetCursor, 0);
            packetCursor = submitSprite(packetCursor, &moon->sprite);
            packetCursor = packetState(packetCursor, 0);
        }
    }
}
