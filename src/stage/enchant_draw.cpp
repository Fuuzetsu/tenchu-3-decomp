#include "cut_billboards.h"
#include "enchantment.h"
#include "screen.h"

void drawEnchantSparks(Enchantment *effect, CutSprites<40> *sprites)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderEnchantSparks(effect, sprites, screen);
}

void drawEnchantArcs(Enchantment *effect, EnchantArcs *bolt)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderEnchantArcs(effect, bolt, screen);
}

void drawEnchantFlash(EnchantBurst *effect, EnchantFlash *flash)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderEnchantFlash(effect, flash, screen);
}

void drawEnchantDust(EnchantBurst *effect, EnchantDust *dust)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderEnchantDust(effect, dust, screen);
}

void renderEnchantSparks(Enchantment *effect, CutSprites<40> *sprites, int screen)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(screen, world, *sprites, 40, LIVE_ONLY, 160, 0x504060, drawTextureQuad<BlendOne>);
}

// Even the second pass goes to view zero.
void renderEnchantArcs(Enchantment *effect, EnchantArcs *bolt, int screen)
{
    ApiMatrix viewMatrix, identityMatrix;
    TexturedPoint corners[4];
    effectView(0, &viewMatrix);
    apiIdentity(&identityMatrix);
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    corners[0].v = corners[1].v = 144.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (int arc = 0; arc < 10; ++arc) {
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        appendEffectFloat(0);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&identityMatrix);
        int drawn = 0;
        for (int j = 0; j < 7; ++j) {
#include "arc_segment.inl"
            unsigned char fade[2];
            fade[0] = (unsigned char)((8 - j) * 10);
            fade[1] = (unsigned char)((8 - j - 1) * 10);
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | 0x6e80b2;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | 0x6e80b2;
            APPEND_WORLD_VERTEX(corners[0]);
            APPEND_WORLD_VERTEX(corners[1]);
            APPEND_WORLD_VERTEX(corners[3]);
            APPEND_WORLD_VERTEX(corners[2]);
            ++drawn;
        }
        appendEffectWord(drawn);
        endEffect();
    }
}

void renderEnchantFlash(EnchantBurst *effect, EnchantFlash *flash, int screen)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint corners[4];
    float rx, vertical;
    effectView(screen, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    if (!flash->alpha)
        return;
    if (!flash->phase)
        return;
    if (!flash->life)
        return;
    world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
    world.rows[3].y = -effect->center.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->center.z);
    rx = cosine(flash->angle) * flash->radius;
    vertical = sine(flash->angle) * flash->radius;
    corners[0].x = -rx;
    corners[0].y = -vertical;
    corners[1].x = FLOAT_COMPONENT(vertical);
    corners[1].y = -rx;
    corners[2].x = -vertical;
    corners[2].y = FLOAT_COMPONENT(rx);
    corners[3].x = FLOAT_COMPONENT(rx);
    corners[3].y = FLOAT_COMPONENT(vertical);
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].u = corners[2].u = 128.5f / 256;
    corners[1].u = corners[3].u = 191.5f / 256;
    corners[0].v = corners[1].v = 128.5f / 256;
    corners[2].v = corners[3].v = 191.5f / 256;
    corners[0].color = corners[1].color = corners[2].color = corners[3].color =
        (unsigned(flash->alpha) << 24) | 0x804040;
    test = ApiVector4(0, 0, 0, 1);
    QUEUE_EFFECT_QUAD(screen, world, viewMatrix, test, corners, drawTextureQuad<BlendOne>, 2, return);
}

void renderEnchantDust(EnchantBurst *effect, EnchantDust *dust, int screen)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(screen, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 255.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 95.5f / 256;
    for (slot = 0; slot < 30; ++slot) {
        // The executable tests the two array addresses, never the current elements.
        if (!dust->phase)
            continue;
        if (!dust->life)
            continue;
        world.rows[3].x = FLOAT_COMPONENT(dust->position[slot].x);
        world.rows[3].y = -dust->position[slot].y;
        world.rows[3].z = FLOAT_COMPONENT(dust->position[slot].z);
        face[0].x = -dust->radius[slot];
        face[0].y = -dust->radius[slot];
        face[1].x = FLOAT_COMPONENT(dust->radius[slot]);
        face[1].y = -dust->radius[slot];
        face[2].x = -dust->radius[slot];
        face[2].y = FLOAT_COMPONENT(dust->radius[slot]);
        face[3].x = FLOAT_COMPONENT(dust->radius[slot]);
        face[3].y = FLOAT_COMPONENT(dust->radius[slot]);
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(dust->alpha[slot]) << 24) | 0x804040;
        test = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, world, viewMatrix, test, face, drawTextureQuad<BlendOne>, 6, continue);
    }
}
