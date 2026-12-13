#include "cut_billboards.h"
#include "cut_sprites.h"

void renderMothFlash(MothFlash *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(0, world, effect->sprites, 8, LIVE_ONLY, 160, 0x804010, drawTextureQuad<BlendOne>);
}

void renderCutDust(CutDust *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(0, world, effect->sprites, 60, LIVE_ONLY, 0, 0x282820, drawTextureQuad<InverseSourceAlpha>);
}

void renderDarkAura(DarkAura *effect)
{
    ApiMatrix billboard, viewMatrix;
    DRAW_SPRITES(0, billboard, effect->sprites, 16, LIVE_ONLY, 0, 0x0a0a1e, drawTextureQuad<InverseSourceAlpha>);
}

void renderHeadFlame(HeadFlame *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(0, world, *effect, 30, ALL_SLOTS, 160, 0x402030, drawTextureQuad<BlendOne>);
}

void renderCurse(Curse *effect, CutSprites<32> *sprites)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(0, world, *sprites, 32, LIVE_ONLY, 160, 0x202020, subtractTextureQuad);
}

void drawMothFlash(void *data)
{
    MothFlash *effect = (MothFlash *)data;
    renderMothFlash(effect);
}

void drawCutDust(void *data)
{
    CutDust *effect = (CutDust *)data;
    renderCutDust(effect);
}

void drawDarkAura(void *data)
{
    DarkAura *effect = (DarkAura *)data;
    renderDarkAura(effect);
}

void drawHeadFlame(void *data)
{
    HeadFlame *effect = (HeadFlame *)data;
    renderHeadFlame(effect);
}

void drawCurseParticles(Curse *effect, CutSprites<32> *sprites)
{
    renderCurse(effect, sprites);
}

void drawCurse(void *data)
{
    Curse *effect = (Curse *)data;
    drawCurseParticles(effect, &effect->sprites);
}
