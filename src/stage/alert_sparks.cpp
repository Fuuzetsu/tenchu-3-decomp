#include "stage_hud.h"
#include "controller.h"
#include "projection.h"
#include "screen.h"
#include "settings.h"
#include "stealth_gauge.h"
#include "view.h"

extern "C" float cosf(float angle);
extern "C" float sinf(float angle);

AlertSparks *startAlertSparks(AlertDisplay *display)
{
    AlertSparks *effect = (AlertSparks *)createTask(updateAlertSparks, 23000, sizeof(AlertSparks), "Gfire");
    int particle;
    if (effect) {
        effect->alternate = drawAlertSparks;
        effect->group = 17;
        effect->owner = display->owner;
        effect->source = display;
        effect->remaining = 30;
        for (particle = 0; particle < AlertSparkCount; ++particle) {
            effect->angle[particle] = 0.0f;
            effect->spin[particle] = 0.0f;
            effect->spawned[particle] = 0;
            effect->phase[particle] = 0;
        }
        effect->ending = 0;
    }
    return effect;
}

void updateAlertSparks(void *task)
{
    AlertSparks *effect = (AlertSparks *)task;
    int particle;
    if ((stageSignals & EndStage) || !effect->remaining) {
        destroyTask((Task *)task);
        return;
    }
    for (particle = 0; particle < AlertSparkCount; ++particle) {
        switch (effect->phase[particle]) {
        case 0:
            effect->dx[particle] = (randomUnit() + -0.5f) * 4.0f;
            effect->dy[particle] = (randomUnit() + -0.7f) * 5.0f;
            switch (gameLanguage) {
            case Japanese:
                if (effect->owner->alert & 2) {
                    effect->dx[particle] *= 0.55f;
                    effect->dy[particle] *= 0.55f;
                }
                break;
            }
            if (!effect->spawned[particle]) {
                effect->dx[particle] *= 1.5f;
                effect->dy[particle] *= 1.5f;
            }
            effect->x[particle] = effect->dx[particle] * 6.0f;
            effect->y[particle] = effect->dy[particle] * 7.0f;
            effect->y[particle] += 5.0f;
            effect->angle[particle] = (randomUnit() + -0.5f) * 3.1415927f;
            effect->spin[particle] = (randomUnit() + -0.5f) * 0.3f;
            effect->life[particle] = randomBelow(30);
            effect->size[particle] = 36.0f;
            effect->alpha[particle] = effect->life[particle] << 3;
            effect->tile[particle] = randomBelow(4);
            effect->spawned[particle] = 1;
            ++effect->phase[particle];
            break;
        case 1:
            effect->dx[particle] *= 0.95f;
            effect->dy[particle] *= 0.95f;
            effect->dy[particle] -= 0.1f;
            effect->x[particle] += effect->dx[particle];
            effect->y[particle] += effect->dy[particle];
            effect->angle[particle] = wrapAngle(effect->angle[particle] + effect->spin[particle]);
            if (effect->life[particle]) {
                --effect->life[particle];
            } else {
                switch (gameLanguage) {
                case Japanese:
                    if (effect->owner->alert & 10)
                        effect->phase[particle] = 0;
                    break;
                default:
                    if (effect->owner->alert & 8)
                        effect->phase[particle] = 0;
                }
            }
            effect->size[particle] -= 1.0f;
            if (effect->alpha[particle] >= 8)
                effect->alpha[particle] -= 8;
            if (!(effect->life[particle] % 6))
                ++effect->tile[particle];
            if (effect->tile[particle] > 3)
                effect->tile[particle] = 0;
            break;
        }
    }

    // Respawn while the alert holds, then leave the last sparks to fade.
    switch (gameLanguage) {
    case Japanese:
        if (!(effect->owner->alert & 10))
            effect->ending = 1;
        break;
    default:
        if (!(effect->owner->alert & 8))
            effect->ending = 1;
    }
    if (effect->ending && effect->remaining)
        --effect->remaining;
    drawAlertSparks(task);
}

void drawAlertSparks(void *task)
{
    AlertSparks *sparks = (AlertSparks *)task;
    selectPacketLayer(1, 1);
    if (!showStageOverlay())
        return;
    if (isSessionConnected() &&
        !((!sparks->owner->player && isSessionHost()) || (sparks->owner->player == 1 && !isSessionHost())))
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = setPacketTexture(packetCursor, 6);
    packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    if (!(gameFlags & SplitScreen))
        packetCursor = passPacket(packetCursor, 0);
    else if (!sparks->source->player)
        packetCursor = passPacket(packetCursor, 1);
    else
        packetCursor = passPacket(packetCursor, 2);
    submitAlertSparks(sparks);
    if (gameFlags & SplitScreen)
        packetCursor = passPacket(packetCursor, 0);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

void submitAlertSparks(AlertSparks *sparks)
{
    int sinPart, centerY;
    TexturedPacket polygon;
    int i, cosPart;
    centerY = fixedCoordinate(sparks->source->y * viewports[0].scaleY * 2.0f);
    polygon.flags = 0x140;
    polygon.position[0].z = polygon.position[1].z = polygon.position[2].z = polygon.position[3].z = 0xffffef;
    switch (gameLanguage) {
    case Japanese:
        polygon.uv[0].v = polygon.uv[1].v = 0xa08;
        break;
    default:
        polygon.uv[0].v = polygon.uv[1].v = 0x608;
    }
    polygon.uv[2].v = polygon.uv[3].v = polygon.uv[0].v + 0x1f0;
    for (i = 0; i < AlertSparkCount; ++i) {
        if (!sparks->phase[i])
            continue;
        polygon.position[0].x = polygon.position[1].x = polygon.position[2].x = polygon.position[3].x =
            (sparks->source->x << 4) + fixedCoordinate(sparks->x[i]) + 0x6c00;
        polygon.position[0].y = polygon.position[1].y = polygon.position[2].y = polygon.position[3].y =
            centerY + (fixedCoordinate(sparks->y[i]) >> 1) + 0x7900;
        cosPart = fixedCoordinate(cosf(sparks->angle[i]) * sparks->size[i]);
        sinPart = fixedCoordinate(sinf(sparks->angle[i]) * sparks->size[i]);
        polygon.position[0].x -= cosPart;
        polygon.position[0].y -= sinPart >> 1;
        polygon.position[1].x += sinPart;
        polygon.position[1].y -= cosPart >> 1;
        polygon.position[2].x -= sinPart;
        polygon.position[2].y += cosPart >> 1;
        polygon.position[3].x += cosPart;
        polygon.position[3].y += sinPart >> 1;
        polygon.uv[0].u = polygon.uv[2].u = ((sparks->tile[i] << 5) << 4) + 8;
        polygon.uv[1].u = polygon.uv[3].u = polygon.uv[0].u + 0x1f0;
        switch (gameLanguage) {
        case Japanese:
            if (sparks->owner->alert & 8)
                polygon.color[0].rgba = (sparks->alpha[i] << 24) | 0x0a58e4;
            else
                polygon.color[0].rgba = (sparks->alpha[i] << 24) | 0x763228;
            break;
        default:
            polygon.color[0].rgba = (sparks->alpha[i] << 24) | 0x808080;
        }
        packetCursor = submitTexturedQuad(packetCursor, &polygon);
    }
}
