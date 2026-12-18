#include "fade.h"
#include "game_math.h"
#include "overlay.h"
#include "packet_api.h"
#include "screen.h"

struct FadeState {
    int frames;
    union { float dimmer; unsigned dimmerBits; };
    float step;
    int mode;
    union { float opacity; unsigned opacityBits; };
};

FadeState fade;

void drawFade()
{
    if (!(gameFlags & GamePaused)) {
        if (fade.frames > 0) {
            --fade.frames;
            fade.opacity += fade.step;
        } else if (fade.frames == 0) {
            // Snap on the frame after the final step, then signal completion.
            if (fade.mode & 1)
                fade.opacity = 0.0f;
            else if (fade.mode != ToHalfBlack)
                fade.opacity = 128.0f;
            else
                fade.opacity = 64.0f;
            --fade.frames;
        }
    }

    screenFadeAlpha = (short)truncateFloat(fade.opacity + 0.5f);

    RectPacket rect;
    rect.flags = EnableBlend;
    rect.corners[0].x = 0x6c00;
    rect.corners[0].y = 0x7880;
    rect.corners[1].x = 0x9400;
    rect.corners[1].y = 0x8780;
    rect.corners[0].z = rect.corners[1].z = 0x1ffffff;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    packetCursor = passPacket(packetCursor, 0);
    // Both draw tests check the complete bit pattern, including the sign of zero.
    if (fade.opacityBits) {
        if (fade.mode & 2) {
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            rect.rgba = ((short)(screenFadeAlpha / 128.0f * 255.0f) << 24) | 0xffffff;
        } else {
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            rect.rgba = (short)(screenFadeAlpha / 128.0f * 255.0f) << 24;
        }
        deferFade(&rect);
    }
    if (fade.dimmerBits) {
        int alpha = truncateFloat(fade.dimmer);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        rect.rgba = (alpha << 1) << 24;
        rect.corners[0].z = rect.corners[1].z = 0xfffffe;
        submitRectangle(packetCursor, &rect);
    }
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}

void setDimmer(float amount)
{
    fade.dimmer = amount * 128.0f;
}

void startFade(int frames, FadeMode mode)
{
    fade.frames = frames;
    fade.mode = mode;
    switch (mode) {
    default:
        fade.step = (128.0f - fade.opacity) / frames;
        break;
    case FromBlack:
    case FromWhite:
        fade.opacity = 128.0f;
        fade.step = -128.0f / frames;
        break;
    case FromHalfBlack:
        fade.opacity = 64.0f;
        fade.step = -64.0f / frames;
        break;
    case ToHalfBlack:
        fade.opacity = 0.0f;
        fade.step = (64.0f - fade.opacity) / frames;
        break;
    }
}

void finishFade(FadeMode mode)
{
    fade.frames = 0;
    fade.mode = mode & 3;
}

int fadeComplete()
{
    if (fade.frames < 0)
        return 1;
    return 0;
}
