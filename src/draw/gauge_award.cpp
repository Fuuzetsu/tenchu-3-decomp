#include "stealth_gauge.h"
#include "linkage.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

// The ninth symbol comes from texture 2, the rest from texture 9.
DATA_SECTION short gaugeU[9] = {8, 1032, 2056, 3080, 8, 1032, 2056, 3080, 3080};
DATA_SECTION short glyphV[9] = {1032, 1032, 1032, 1032, 3080, 3080, 3080, 3080, 3080};
DATA_SECTION short glowV[9] = {8, 8, 8, 8, 2056, 2056, 2056, 2056, 2056};

void submitGaugeGlow(GaugeAward *award, GaugeGlyph *glow);
void submitGaugeGlyph(GaugeAward *award, GaugeGlyph *glyph);
void submitGaugeBurst(GaugeAward *award, GaugeBurst *burst);
void submitGaugeShadow(GaugeAward *award, GaugeGlyph *shadow);

void drawGaugeGlow(GaugeAward *award, GaugeGlyph *glow)
{
    if (!award->phase)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = clearPacketTexture(packetCursor);
    if (award->index < LastSymbol)
        packetCursor = setPacketTexture(packetCursor, 9);
    else
        packetCursor = setPacketTexture(packetCursor, 2);
    packetCursor = setPacketBlend(packetCursor, 0x48);
    submitGaugeGlow(award, glow);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

void submitGaugeGlow(GaugeAward *award, GaugeGlyph *glow)
{
    TexturedPacket quad;
    quad.position[0].x = quad.position[2].x = 0x7380;
    quad.position[1].x = quad.position[3].x = 0x8000;
    quad.position[0].y = quad.position[1].y = 0x7ec0 - fixedCoordinate(100.0f * viewports[0].scaleY);
    quad.position[2].y = quad.position[3].y = 0x7ec0 + fixedCoordinate(100.0f * viewports[0].scaleY);
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xfffffe;
    quad.uv[0].u = quad.uv[2].u = gaugeU[award->index];
    quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + 1008;
    quad.uv[0].v = quad.uv[1].v = glowV[award->index];
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + 1008;
    quad.flags = FixedUV | EnableBlend;
    quad.color[0].rgba = ((unsigned)glow->alpha << 24) | 0x808080;
    packetCursor = submitTexturedQuad(packetCursor, &quad);
}

void drawGaugeGlyph(GaugeAward *award, GaugeGlyph *glyph)
{
    if (!award->phase)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = clearPacketTexture(packetCursor);
    if (award->index < LastSymbol)
        packetCursor = setPacketTexture(packetCursor, 9);
    else
        packetCursor = setPacketTexture(packetCursor, 2);
    packetCursor = setPacketBlend(packetCursor, 0x48);
    submitGaugeGlyph(award, glyph);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

void submitGaugeGlyph(GaugeAward *award, GaugeGlyph *glyph)
{
    TexturedPacket quad;
    quad.position[0].x = quad.position[2].x = glyph->x + 0x79c0 - (glyph->spread + 1600);
    quad.position[1].x = quad.position[3].x = glyph->x + glyph->spread + 0x8000;
    quad.position[0].y = quad.position[1].y =
        glyph->y + 0x7ec0 - fixedCoordinate(((glyph->spread + 1600) >> 4) * viewports[0].scaleY);
    quad.position[2].y = quad.position[3].y =
        glyph->y + 0x7ec0 + fixedCoordinate(((glyph->spread + 1600) >> 4) * viewports[0].scaleY);
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xffffff;
    quad.uv[0].u = quad.uv[2].u = gaugeU[award->index];
    quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + 1008;
    quad.uv[0].v = quad.uv[1].v = glyphV[award->index];
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + 1008;
    quad.color[0].rgba = ((unsigned)glyph->alpha << 24) | (glyph->alpha << 16) | (glyph->alpha << 8) | glyph->alpha;
    quad.flags = FixedUV | EnableBlend;
    packetCursor = submitTexturedQuad(packetCursor, &quad);
}

void drawGaugeBurst(GaugeAward *award, GaugeBurst *burst)
{
    if (!award->phase)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 2);
    packetCursor = setPacketBlend(packetCursor, 0x48);
    submitGaugeBurst(award, burst);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}

void submitGaugeBurst(GaugeAward *award, GaugeBurst *burst)
{
    FanPoint point;
    point.flags = FixedUV | EnableBlend;
    packetCursor = beginPacketFan(packetCursor, &point);
    for (int i = 0; i < 10; ++i) {
        switch (i) {
        case 0:
            point.position.x = fixedCoordinate(burst->centerX);
            point.position.y = fixedCoordinate(burst->centerY);
            point.uv.u = 3840;
            point.uv.v = 2040;
            break;
        case 1:
        case 9:
            point.position.x = fixedCoordinate(burst->x);
            point.position.y = fixedCoordinate(burst->y);
            point.uv.u = 3592;
            point.uv.v = 1032;
            break;
        case 2:
            point.position.x = fixedCoordinate(burst->x) + 3200;
            point.position.y = fixedCoordinate(burst->y) + 160;
            point.uv.u = 4088;
            point.uv.v = 1032;
            break;
        case 3:
            point.position.x = fixedCoordinate(burst->x) + 6400;
            point.position.y = fixedCoordinate(burst->y);
            point.uv.u = 3592;
            point.uv.v = 1032;
            break;
        case 4:
            point.position.x = fixedCoordinate(burst->x) + 6080;
            point.position.y = fixedCoordinate(burst->y) + 1600;
            point.uv.u = 4088;
            point.uv.v = 1032;
            break;
        case 5:
            point.position.x = fixedCoordinate(burst->x) + 6400;
            point.position.y = fixedCoordinate(burst->y) + 3200;
            point.uv.u = 3592;
            point.uv.v = 1032;
            break;
        case 6:
            point.position.x = fixedCoordinate(burst->x) + 3200;
            point.position.y = fixedCoordinate(burst->y) + 3040;
            point.uv.u = 4088;
            point.uv.v = 1032;
            break;
        case 7:
            point.position.x = fixedCoordinate(burst->x);
            point.position.y = fixedCoordinate(burst->y) + 3200;
            point.uv.u = 3592;
            point.uv.v = 1032;
            break;
        case 8:
            point.position.x = fixedCoordinate(burst->x) + 320;
            point.position.y = fixedCoordinate(burst->y) + 1600;
            point.uv.u = 4088;
            point.uv.v = 1032;
            break;
        }
        point.position.z = 0xfffffd;
        point.rgba = ((burst->alpha * 2 / 3) << 24) | 0x888080;
        point.flags = FixedUV | EnableBlend;
        packetCursor = submitFanPoint(packetCursor, &point);
    }
    finishPackets(packetCursor);
}

void drawGaugeShadow(GaugeAward *award, GaugeGlyph *shadow)
{
    if (!award->phase)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = clearPacketTexture(packetCursor);
    if (award->index < LastSymbol)
        packetCursor = setPacketTexture(packetCursor, 9);
    else
        packetCursor = setPacketTexture(packetCursor, 2);
    packetCursor = setPacketBlend(packetCursor, 0x44);
    submitGaugeShadow(award, shadow);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

void submitGaugeShadow(GaugeAward *award, GaugeGlyph *shadow)
{
    TexturedPacket quad;
    quad.position[0].x = quad.position[2].x = shadow->x + 0x7380;
    quad.position[1].x = quad.position[3].x = shadow->x + 0x8000;
    quad.position[0].y = quad.position[1].y = shadow->y + 0x7ec0 - fixedCoordinate(100.0f * viewports[0].scaleY);
    quad.position[2].y = quad.position[3].y = shadow->y + 0x7ec0 + fixedCoordinate(100.0f * viewports[0].scaleY);
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xfffffc;
    quad.uv[0].u = quad.uv[2].u = gaugeU[award->index];
    quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + 1008;
    quad.uv[0].v = quad.uv[1].v = glowV[award->index];
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + 1008;
    quad.flags = FixedUV | EnableBlend;
    quad.color[0].rgba = ((unsigned)shadow->alpha << 24) | 0x101040;
    packetCursor = submitTexturedQuad(packetCursor, &quad);
}
