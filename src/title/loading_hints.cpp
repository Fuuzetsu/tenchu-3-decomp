#include "loading.h"
#include "packet_api.h"
#include "stage_resources.h"

extern "C" float sinf(float angle);

void drawLoadingHints(float alpha, int time)
{
    SpritePacket strip;
    int index;
    float brightness = 0;
    if (alpha < 0)
        alpha = 0;
    if (alpha > 1)
        alpha = 1;
    if (currentStage > 9 && currentStage < 29)
        return;

    // The original four-strip index survives the switch to a common texture.
    index = currentStage * 4 + 1;
    switch ((int)stageLayout) {
    case 1:
        index += 40;
        break;
    case 2:
        index += 80;
        break;
    }
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 0, 0);
    packetCursor = setPacketTexture(packetCursor, 19);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    strip.flags = EnableBlend | FixedUV;
    strip.rgba = ((unsigned)(truncateFloat(alpha * 128) & 255) << 24) | 0x808080;
    strip.corners[0].x = 1728 << 4;
    strip.corners[1].x = (1728 + 640) << 4;
    strip.uv[0].u = 8;
    strip.uv[1].u = (640 << 4) - 8;
    strip.uv[0].v = 8;
    strip.uv[1].v = (72 << 4) - 8;
    strip.corners[0].y = (1936 + 4) << 4;
    strip.corners[1].y = ((1936 + 40) << 4) - 8;
    strip.corners[0].z = strip.corners[1].z = 0xffffff;
    prepareSprite(&strip, 2);
    packetCursor = submitSprite(packetCursor, &strip);
    if (time < 960) {
        brightness = sinf(time / 960.0f * 3.1415927f) * 192 * alpha;
        if (brightness > 128)
            brightness = 128;
        strip.uv[0].v = (72 << 4) + 8;
        strip.uv[1].v = (120 << 4) - 8;
    } else if (time < 1920) {
        brightness = sinf((time - 960) / 960.0f * 3.1415927f) * 192 * alpha;
        if (brightness > 128)
            brightness = 128;
        strip.uv[0].v = (120 << 4) + 8;
        strip.uv[1].v = (168 << 4) - 8;
    } else if (time < 2880) {
        brightness = sinf((time - 1920) / 960.0f * 3.1415927f) * 192 * alpha;
        if (brightness > 128)
            brightness = 128;
        strip.uv[0].v = (168 << 4) + 8;
        strip.uv[1].v = (216 << 4) - 8;
    }
    strip.corners[0].y = (1936 + 175) << 4;
    strip.corners[1].y = (1936 + 199) << 4;
    strip.corners[0].z = strip.corners[1].z = 0xffffff;
    strip.rgba = ((unsigned)(truncateFloat(brightness) & 255) << 24) | 0x808080;
    prepareSprite(&strip, 2);
    packetCursor = submitSprite(packetCursor, &strip);
    packetCursor = packetState(packetCursor, 0);
}
