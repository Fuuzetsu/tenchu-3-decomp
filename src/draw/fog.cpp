#include "environment.h"
#include "game_math.h"
#include "render.h"
#include "screen.h"

// At 0x2aa5d0 the first argument word is returned in EAX. Here that word
// holds a floating-point render state, not a packet pointer.
extern unsigned floatBits(float value);

void setFog(float start, float end, int, int, int, int, float scale)
{
    fogStart = start;
    fogEnd = end;
    fogRangeSquared = (end * end + 1000000.0f) / scale;
    fogRangeLimit = truncateFloat(fogRangeSquared);
    fogScale = scale;

    // Xbox clears both copies regardless of the four supplied color channels.
    savedFogColor.r = fogColor.r = 0;
    savedFogColor.g = fogColor.g = 0;
    savedFogColor.b = fogColor.b = 0;
    savedFogColor.a = fogColor.a = 0;
    screenEffects &= ~FogOverride;

    SetRenderState(FogColor, ((fogColor.a & 255u) << 24) |
                             ((fogColor.r & 255u) << 16) |
                             ((fogColor.g & 255u) << 8) | (fogColor.b & 255u));
    SetRenderState(FogStart, floatBits(start / 2.0f));
    SetRenderState(FogEnd, floatBits(end * 2.0f));
}
