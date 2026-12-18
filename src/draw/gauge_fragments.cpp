#include "stealth_gauge.h"
#include "fade.h"
#include "linkage.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

DATA_SECTION unsigned displayFlags = 0;
DATA_SECTION unsigned char hideOverlay = 0;

int showStageOverlay()
{
    int visible = 1;
    if ((displayFlags & 0x40000) || (missionFlags & 1) || gameplaySuspended() ||
        screenFadeAlpha >= 128 || hideOverlay == 1)
        visible = 0;
    return visible;
}

GaugeFragments *scatterGaugeSymbol(int index)
{
    GaugeFragments *fragments = (GaugeFragments *)createTask(updateGaugeFragments, 23000, sizeof(GaugeFragments), "SSGfr");
    if (fragments) {
        fragments->alternate = drawGaugeFragments;
        fragments->group = 3;
        fragments->originX = (float)(index * 20 + 36);
        fragments->originY = 348.0f;
        fragments->remaining = 35;
        for (int i = 0; i < FragmentCount; ++i) {
            fragments->angle[i] = 0.0f;
            fragments->phase[i] = 0;
        }
    }
    return fragments;
}

void updateGaugeFragments(void *task)
{
    GaugeFragments *fragments = (GaugeFragments *)task;
    if ((stageSignals & EndStage) || !fragments->remaining) {
        destroyTask((Task *)task);
        return;
    }
    for (int i = 0; i < FragmentCount; ++i) {
        switch (fragments->phase[i]) {
        case 0:
            fragments->dx[i] = (randomUnit() + -0.5f) * 2.0f;
            fragments->dy[i] = (randomUnit() + -0.7f) * 1.0f;
            fragments->x[i] = fragments->originX + fragments->dx[i] * 4.0f;
            fragments->y[i] = fragments->originY + fragments->dy[i] * 4.0f;
            fragments->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
            fragments->spin[i] = (randomUnit() + -0.5f) * 0.5f;
            fragments->life[i] = randomBelow(30);
            fragments->size[i] = 20.0f;
            fragments->alpha[i] = fragments->life[i] * 8;
            fragments->tile[i] = randomBelow(4);
            ++fragments->phase[i];
            break;
        case 1:
            fragments->dx[i] *= 0.95f;
            fragments->dy[i] *= 0.95f;
            fragments->dy[i] -= 0.1f;
            fragments->x[i] += fragments->dx[i];
            fragments->y[i] += fragments->dy[i];
            fragments->angle[i] = wrapAngle(fragments->angle[i] + fragments->spin[i]);
            if (fragments->life[i])
                --fragments->life[i];
            else if (fragments->remaining >= 30)
                fragments->phase[i] = 0;
            fragments->size[i] -= 0.4f;
            if (fragments->alpha[i] >= 8)
                fragments->alpha[i] -= 8;
            if (fragments->life[i] % 6 == 0)
                ++fragments->tile[i];
            if (fragments->tile[i] > 3)
                fragments->tile[i] = 0;
            break;
        }
    }
    if (fragments->remaining)
        --fragments->remaining;
    drawGaugeFragments(task);
}

void drawGaugeFragments(void *task)
{
    GaugeFragments *fragments = (GaugeFragments *)task;
    if (!showStageOverlay())
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = setPacketTexture(packetCursor, 6);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    submitGaugeFragments(fragments);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

void submitGaugeFragments(GaugeFragments *fragments)
{
    int cosPart, i;
    TexturedPacket quad;
    int sinPart;
    quad.flags = FixedUV | EnableBlend;
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xffffff;
    quad.uv[0].v = quad.uv[1].v = 1544;
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + 496;

    for (i = 0; i < FragmentCount; ++i) {
        if (i == 15)
            packetCursor = setPacketBlend(packetCursor, PacketAdditive);
        quad.position[0].x = quad.position[1].x = quad.position[2].x = quad.position[3].x =
            fixedCoordinate(fragments->x[i]) + 0x6c00;
        quad.position[0].y = quad.position[1].y = quad.position[2].y = quad.position[3].y =
            fixedCoordinate(fragments->y[i] * viewports[0].scaleY) + 0x7900;
        cosPart = fixedCoordinate(cosine(fragments->angle[i]) * fragments->size[i]);
        sinPart = fixedCoordinate(sine(fragments->angle[i]) * fragments->size[i]);
        quad.position[0].x -= cosPart;
        quad.position[0].y -= truncateFloat(sinPart * viewports[0].scaleY);
        quad.position[1].x += sinPart;
        quad.position[1].y -= truncateFloat(cosPart * viewports[0].scaleY);
        quad.position[2].x -= sinPart;
        quad.position[2].y += truncateFloat(cosPart * viewports[0].scaleY);
        quad.position[3].x += cosPart;
        quad.position[3].y += truncateFloat(sinPart * viewports[0].scaleY);
        quad.uv[0].u = quad.uv[2].u = (fragments->tile[i] * 32 << 4) + 8;
        quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + 496;
        quad.color[0].rgba = ((unsigned)fragments->alpha[i] << 24) | 0x808080;
        packetCursor = submitTexturedQuad(packetCursor, &quad);
    }
}
