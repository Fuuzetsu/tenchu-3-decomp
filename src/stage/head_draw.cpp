#include "enemy_aura.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"

void drawHeadGlow(HeadEffect *emitter, AuraLayer *effect)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderHeadGlow(emitter, effect, screen);
}

void drawHeadMist(HeadEffect *emitter, AuraLayer *effect)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderHeadMist(emitter, effect, screen);
}

#define HEAD_COLOR 0x2e262e
void renderHeadGlow(HeadEffect *emitter, AuraLayer *effect, int screen)
#include "aura_layer_draw.inl"
#undef HEAD_COLOR

#define AURA_MIST
#define HEAD_COLOR 0x1e3232
void renderHeadMist(HeadEffect *emitter, AuraLayer *effect, int screen)
#include "aura_layer_draw.inl"
#undef HEAD_COLOR
#undef AURA_MIST
