#include "stealth_gauge.h"
#include "packet_api.h"
#include "screen.h"
#include "stage_props.h"

StealthGauge *createStealthGauge(short player)
{
    StealthGauge *display;
    if (gameFlags & SplitScreen)
        return 0;
    if (currentStage == 17)
        return 0;
    if (stageLayout == 2)
        return 0;
    if (currentStage >= 10 && currentStage <= 15)
        return 0;
    if (currentStage >= 20 && currentStage <= 27)
        return 0;
    display = (StealthGauge *)createTask(updateStealthGauge, 23000, sizeof(StealthGauge), "SSgau");
    if (display) {
        display->alternate = drawStealthGauge;
        display->group = 3;
        display->player = player;
        display->pulse = 0;
    }
    return display;
}

void updateStealthGauge(void *task)
{
    StealthGauge *display = (StealthGauge *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    --display->pulse;
    if (display->pulse < 0)
        display->pulse += 120;
    drawStealthGauge(task);
}

void drawStealthGauge(void *task)
{
    StealthGauge *display = (StealthGauge *)task;
    if (!showStageOverlay())
        return;
    selectPacketLayer(6, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 8);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    drawGaugeBackground(display);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    drawGaugeFill(display);
    packetCursor = packetState(packetCursor, 1);
}

// The nine symbols overlap by four pixels. A partial symbol crops
// the top of both the 24-pixel screen rectangle and its texture region.
void drawGaugeFill(StealthGauge *display)
{
    short filled = missionStats[display->player].displayedGauge / PointsPerSymbol;
    short points = missionStats[display->player].displayedGauge % PointsPerSymbol;
    TexturedPacket quad;
    int i;
    quad.flags = FixedUV | EnableBlend | SmoothShading;
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xfffffd;
    for (i = 0; i < LastSymbol + 1; ++i) {
        quad.position[0].x = quad.position[2].x = (i * 20 + 24) * 16 + 0x6c00;
        quad.position[1].x = quad.position[3].x = quad.position[0].x + 24 * 16;
        quad.position[0].y = quad.position[1].y = 0x8380;
        if (i == filled && points)
            quad.position[0].y = quad.position[1].y = (4 - points) * 6 * 8 + 0x8380;
        quad.position[2].y = quad.position[3].y = 0x8440;
        prepareSprite((SpritePacket *)&quad, 4);
        quad.uv[0].u = quad.uv[2].u = (short)(i % 8 * 32 * 16 + 8);
        quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + 31 * 16;
        quad.uv[0].v = quad.uv[1].v = (short)((i / 8 * 64 + 32) * 16 + 8);
        quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + 31 * 16;
        if (i == filled && points)
            quad.uv[0].v = quad.uv[1].v = (short)(quad.uv[0].v + (4 - points) * 8 * 16);
        if (i < filled) {
            quad.color[0].rgba = quad.color[1].rgba = quad.color[2].rgba = quad.color[3].rgba = 0x60808080;
            if (display->pulse == 57 || display->pulse == 58)
                quad.color[0].rgba = 0xff80ffff;
            if (display->pulse == 59 || display->pulse == 60)
                quad.color[1].rgba = quad.color[2].rgba = 0xff80ffff;
            if (display->pulse == 61 || display->pulse == 62)
                quad.color[3].rgba = 0xff80ffff;
        } else if (i == filled && points) {
            quad.color[0].rgba = quad.color[1].rgba = quad.color[2].rgba = quad.color[3].rgba = 0x30606060;
        } else {
            quad.color[0].rgba = quad.color[1].rgba = quad.color[2].rgba = quad.color[3].rgba = 0;
        }
        packetCursor = submitShadedQuad(packetCursor, &quad);
    }
}

void drawGaugeBackground(StealthGauge *display)
{
    short alpha;
    int i;
    TexturedPacket glyph;
    if (display->pulse < 60)
        alpha = display->pulse * 2;
    else
        alpha = (120 - display->pulse) * 2;
    for (i = 0; i < LastSymbol + 1; ++i) {
        glyph.position[0].x = glyph.position[2].x = (i * 20 + 24) * 16 + 0x6c00;
        glyph.position[1].x = glyph.position[3].x = glyph.position[0].x + 24 * 16;
        glyph.position[0].y = glyph.position[1].y = 0x8380;
        glyph.position[2].y = glyph.position[3].y = glyph.position[0].y + 12 * 16;
        glyph.position[0].z = glyph.position[1].z = glyph.position[2].z = glyph.position[3].z = 0xfffffe;
        prepareSprite((SpritePacket *)&glyph, 4);
        glyph.uv[0].u = glyph.uv[2].u = (short)(i % 8 * 32 * 16 + 8);
        glyph.uv[1].u = glyph.uv[3].u = glyph.uv[0].u + 31 * 16;
        glyph.uv[0].v = glyph.uv[1].v = (short)(i / 8 * 64 * 16 + 8);
        glyph.uv[2].v = glyph.uv[3].v = glyph.uv[0].v + 31 * 16;
        glyph.flags = FixedUV | EnableBlend;
        if (i >= missionStats[display->player].displayedGauge / PointsPerSymbol)
            glyph.color[0].rgba = 0x20c04040;
        else
            glyph.color[0].rgba = (unsigned(alpha + 40) << 24) | 0xc04040;
        packetCursor = submitTexturedQuad(packetCursor, &glyph);
    }
}
