#include "cut_quad.h"
#include "cut_sprites.h"

// Each face uses a 32-pixel tile with a half-pixel inset.
// Head flame draws all slots even on the frame a particle expires.
#define LIVE_ONLY(particles) \
    if (!(particles).phase[slot]) continue; \
    if (!(particles).life[slot]) continue
#define ALL_SLOTS(particles)

#define DRAW_SPRITES(world, particles, count, check, row, tint, callback) \
    ApiVector4 test; \
    TexturedPoint face[4]; \
    int slot; \
    effectView(0, &viewMatrix); \
    apiInverse(&world, 0, &viewMatrix); \
    world.rows[3].w = 1; \
    face[0].z = face[1].z = face[2].z = face[3].z = 0; \
    face[0].v = face[1].v = (row + 0.5f) / 256; \
    face[2].v = face[3].v = (row + 31.5f) / 256; \
    for (slot = 0; slot < count; ++slot) { \
        check(particles); \
        world.rows[3].x = FLOAT_COMPONENT((particles).position[slot].x); \
        world.rows[3].y = -(particles).position[slot].y; \
        world.rows[3].z = FLOAT_COMPONENT((particles).position[slot].z); \
        face[0].x = -(particles).radius[slot]; \
        face[0].y = -(particles).radius[slot]; \
        face[1].x = FLOAT_COMPONENT((particles).radius[slot]); \
        face[1].y = -(particles).radius[slot]; \
        face[2].x = -(particles).radius[slot]; \
        face[2].y = FLOAT_COMPONENT((particles).radius[slot]); \
        face[3].x = FLOAT_COMPONENT((particles).radius[slot]); \
        face[3].y = FLOAT_COMPONENT((particles).radius[slot]); \
        face[0].u = face[2].u = ((particles).tile[slot] * 32 + 0.5f) / 256; \
        face[1].u = face[3].u = face[0].u + 31.0f / 256; \
        face[0].color = face[1].color = face[2].color = face[3].color = \
            (unsigned((particles).alpha[slot]) << 24) | tint; \
        test = ApiVector4(0, 0, 0, 1); \
        QUEUE_EFFECT_QUAD(0, world, viewMatrix, test, face, callback, 6, continue); \
    }

void renderMothFlash(MothFlash *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(world, effect->sprites, 8, LIVE_ONLY, 160, 0x804010, drawTextureQuad<BlendOne>);
}

void renderCutDust(CutDust *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(world, effect->sprites, 60, LIVE_ONLY, 0, 0x282820, drawTextureQuad<InverseSourceAlpha>);
}

void renderDarkAura(DarkAura *effect)
{
    ApiMatrix billboard, viewMatrix;
    DRAW_SPRITES(billboard, effect->sprites, 16, LIVE_ONLY, 0, 0x0a0a1e, drawTextureQuad<InverseSourceAlpha>);
}

void renderHeadFlame(HeadFlame *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(world, *effect, 30, ALL_SLOTS, 160, 0x402030, drawTextureQuad<BlendOne>);
}

void renderCurse(Curse *effect, CutSprites<32> *sprites)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(world, *sprites, 32, LIVE_ONLY, 160, 0x202020, subtractTextureQuad);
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
