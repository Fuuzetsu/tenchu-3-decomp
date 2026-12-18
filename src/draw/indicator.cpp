#include "game_math.h"
#include "linkage.h"
#include "overlay.h"
#include "packet_api.h"
#include "screen.h"

DATA_SECTION SpritePacket indicatorSprite = {};
DATA_SECTION int indicatorGrayscale = 0;
DATA_SECTION float indicatorPhase = 0;
DATA_SECTION float menuIndicatorPhase = 0;
DATA_SECTION float indicatorStrength = 0;

void drawIndicator(int x, int y, int style, float strength)
{
    SpritePacket *sprite = &indicatorSprite;
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    if (indicatorGrayscale) {
        sprite->rgba = 0x80000000 | ((truncateFloat(strength) & 255) << 16) |
                       ((truncateFloat(strength) & 255) << 8) | (truncateFloat(strength) & 255);
    } else {
        sprite->rgba = ((truncateFloat(strength) & 255u) << 24) | 0x808080;
    }
    sprite->flags = FixedUV | EnableBlend;
    sprite->corners[0].x = (x + 1728) << 4;
    sprite->corners[0].y = (y + 1936) << 4;
    sprite->corners[1].x = (x + 1912) << 4;
    sprite->corners[1].y = (y + 1993) << 4;
    sprite->corners[0].z = 0x2ffffff;
    sprite->uv[0].u = 8;
    sprite->uv[1].u = 0xb88;
    sprite->uv[0].v = 8;
    sprite->uv[1].v = 0x718;
    deferIndicator(sprite);
}

void pulseMenuIndicator(int x, int y, int style, int restart)
{
    float strength;
    if (restart) {
        menuIndicatorPhase = 0;
    } else {
        strength = absoluteValue(sine(menuIndicatorPhase) * 128.0f);
        menuIndicatorPhase = wrapAngle(menuIndicatorPhase + 0.034906585f);
        drawIndicator(x, y, style, strength);
    }
}

void pulseIndicator(int x, int y, int style, int restart)
{
    if (restart) {
        indicatorPhase = 0;
    } else {
        indicatorStrength = absoluteValue(sine(indicatorPhase) * 128.0f);
        indicatorPhase = wrapAngle(indicatorPhase + 0.034906585f);
        drawIndicator(x, y, style, indicatorStrength);
    }
}

void fadeIndicator(int x, int y, int style)
{
    if (indicatorStrength <= 1.0f) {
        indicatorPhase = 0;
    } else {
        indicatorStrength *= 0.8f;
        drawIndicator(x, y, style, indicatorStrength);
    }
}
