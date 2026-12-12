#include "effect_queue.h"
#include "render.h"

void drawEffects(int view)
{
    struct {
        int index;
        unsigned shade, depth, writeDepth, blend, vertexColor, lighting, cull;
        unsigned mag, min, alpha, alpha1, alpha2, color, color1, color2;
    } pass;

    if (!readyEffects[view])
        return;
    GetRenderState(ShadeMode, &pass.shade);
    GetRenderState(DepthEnable, &pass.depth);
    GetRenderState(DepthWriteEnable, &pass.writeDepth);
    GetRenderState(AlphaBlendEnable, &pass.blend);
    GetRenderState(ColorVertexEnable, &pass.vertexColor);
    GetRenderState(LightingEnable, &pass.lighting);
    GetRenderState(CullMode, &pass.cull);
    GetStageState(0, MagFilter, &pass.mag);
    GetStageState(0, MinFilter, &pass.min);
    GetStageState(0, AlphaOp, &pass.alpha);
    GetStageState(0, AlphaArg1, &pass.alpha1);
    GetStageState(0, AlphaArg2, &pass.alpha2);
    GetStageState(0, ColorOp, &pass.color);
    GetStageState(0, ColorArg1, &pass.color1);
    GetStageState(0, ColorArg2, &pass.color2);

    SetRenderState(ShadeMode, Gouraud);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 0);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(ColorVertexEnable, 1);
    SetRenderState(LightingEnable, 0);
    SetRenderState(CullMode, 0);
    SetStageState(0, MagFilter, LinearFilter);
    SetStageState(0, MinFilter, LinearFilter);
    SetStageState(0, AlphaOp, Modulate2x);
    SetStageState(0, AlphaArg1, UseTexture);
    SetStageState(0, AlphaArg2, UseDiffuse);
    SetStageState(0, ColorOp, Modulate);
    SetStageState(0, ColorArg1, UseTexture);
    SetStageState(0, ColorArg2, UseDiffuse);

    for (pass.index = 0; pass.index < readyEffects[view]; ++pass.index) {
        ((EffectCallback)(unsigned long)EFFECT_WORDS(view)[EFFECT_OFFSETS(view)[pass.index] + 1].bits)(
            view, EFFECT_OFFSETS(view)[pass.index]);
    }

    SetRenderState(ShadeMode, pass.shade);
    SetRenderState(DepthEnable, pass.depth);
    SetRenderState(DepthWriteEnable, pass.writeDepth);
    SetRenderState(AlphaBlendEnable, pass.blend);
    SetRenderState(ColorVertexEnable, pass.vertexColor);
    SetRenderState(LightingEnable, pass.lighting);
    SetRenderState(CullMode, pass.cull);
    SetStageState(0, MagFilter, pass.mag);
    SetStageState(0, MinFilter, pass.min);
    SetStageState(0, AlphaOp, pass.alpha);
    SetStageState(0, AlphaArg1, pass.alpha1);
    SetStageState(0, AlphaArg2, pass.alpha2);
    SetStageState(0, ColorOp, pass.color);
    SetStageState(0, ColorArg1, pass.color1);
    SetStageState(0, ColorArg2, pass.color2);
}
