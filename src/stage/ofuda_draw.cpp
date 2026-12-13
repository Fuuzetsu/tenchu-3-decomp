#include "effect_render.h"
#include "effect_vertices.h"
#include "ofuda.h"
#include "screen.h"

extern int effectViewIndex;

void drawOfudaEnd(void *task)
{
    FallingOfuda *ofuda = (FallingOfuda *)task;
    int numScreens = 1, screen;
    if (!ofuda->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderOfudaEnd(ofuda);
        if (ofuda->life < 30)
            renderOfudaSmoke(ofuda, &ofuda->smoke, screen);
    }
}

void renderOfudaEnd(FallingOfuda *ofuda)
{
    ApiMatrix world, view;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint corners[4];
    int corner;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
#define SHEET ofuda->corners
#include "ofuda_corners.inl"
    corners[0].color = corners[1].color = corners[2].color = corners[3].color =
        (unsigned(ofuda->alpha) << 24) | 0x808080;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(effectViewIndex, center))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    appendEffectFloat(center.z);
    appendEffectWord(2);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
    endEffect();
}

void renderOfudaSmoke(FallingOfuda *ofuda, OfudaSmoke *smoke, int screen)
#define FALLING_SMOKE
#include "ofuda_smoke_draw.inl"
#undef FALLING_SMOKE
