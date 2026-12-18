#include "draw_queue.h"
#include "packet_api.h"
#include "screen.h"

void drawLetterbox()
{
    ScreenPoint v[4];
    setPacketBlend(0, PacketTranslucent);
    v[0].x = v[2].x = 0.0f;
    v[1].x = v[3].x = 640.0f;
    v[0].y = v[1].y = 0.0f;
    v[2].y = v[3].y = 64.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0xfffffc / 150994944.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0xff000000;
    drawQueue.screenQuad(v);

    v[0].y = v[1].y = 384.0f;
    v[2].y = v[3].y = 480.0f;
    drawQueue.screenQuad(v);
}

void enableRamp(int player)
{
    player &= 1;
    if (gameFlags & 0x04000000) {
        if (player)
            screenEffects |= SecondRamp;
        else
            screenEffects |= FirstRamp;
    } else {
        screenEffects |= InvertedRamp;
    }
}

void disableRamp(int player)
{
    player &= 1;
    if (gameFlags & 0x04000000) {
        if (player)
            screenEffects &= ~SecondRamp;
        else
            screenEffects &= ~FirstRamp;
    } else {
        screenEffects &= ~InvertedRamp;
    }
}

void updateGamma()
{
    if (appliedRamp != requestedRamp) {
        if (requestedRamp)
            SetGammaRamp(2, &invertedRamp);
        else
            SetGammaRamp(2, &normalRamp);
        appliedRamp = requestedRamp;
    }
}

void setFrameBlend(unsigned mode, int amount)
{
    screenEffects = (screenEffects & ~BlendModeMask) | mode;
    if (amount != -1)
        frameBlend = amount;
}
