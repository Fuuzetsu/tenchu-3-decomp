#include "karyu.h"
#include "cut_quad.h"
#include "screen.h"

void updateKaryuRing(Karyu *effect, KaryuRing *ring)
{
    if (positionIsActive(&effect->center)) {
        switch (ring->phase) {
        case 0:
            ring->angle = wrapAngle(randomUnit() * 6.2831855f);
            ring->spin = 0.03f;
            ring->alpha = 60;
            ++ring->phase;
            break;
        case 1:
            ring->angle = wrapAngle(ring->angle + ring->spin);
            if (ring->alpha >= 1)
                ring->alpha -= 1;
        }
    }
    drawKaryuRing(effect, ring);
}

void drawKaryuRing(Karyu *effect, KaryuRing *ring)
{
    int numScreens = 1, screen;
    if (!ring->phase)
        return;
    if (positionIsActive(&effect->center)) {
        if (gameFlags & SplitScreen)
            numScreens = 2;
        for (screen = 0; screen < numScreens; ++screen) {
            effectViewIndex = screen;
            renderKaryuRing(effect, ring);
        }
    }
}

void renderKaryuRing(Karyu *effect, KaryuRing *ring)
{
    ApiMatrix view, world;
    ApiVector4 point(effect->center.x, -effect->center.y, effect->center.z, 1);
    int i;
    TexturedPoint fog[4];
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (i = 0; i < 4; ++i) {
        fog[i].x = effect->center.x;
        fog[i].y = -effect->center.y;
        fog[i].z = effect->center.z;
        fog[i].y += 7;
    }
    fog[0].x -= cosine(ring->angle) * 300;
    fog[0].z += sine(ring->angle) * 300;
    fog[1].x += sine(ring->angle) * 300;
    fog[1].z += cosine(ring->angle) * 300;
    fog[2].x -= sine(ring->angle) * 300;
    fog[2].z -= cosine(ring->angle) * 300;
    fog[3].x += cosine(ring->angle) * 300;
    fog[3].z -= sine(ring->angle) * 300;
    fog[0].u = 0.002f;
    fog[0].v = 0.502f;
    fog[1].u = 0.4373f;
    fog[1].v = 0.502f;
    fog[2].u = 0.002f;
    fog[2].v = 0.9373f;
    fog[3].u = 0.4373f;
    fog[3].v = 0.9373f;
    fog[0].color = fog[1].color = fog[2].color = fog[3].color = (unsigned(ring->alpha) << 24) | 0x808080;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, view, point, fog, drawTextureQuad<BlendOne>, 8, return);
}

void updateKaryuFlash(Karyu *effect, KaryuFlash *flash)
{
    if (positionIsActive(&effect->center)) {
        switch (flash->phase) {
        case 0:
            flash->size = 0;
            flash->alpha = 120;
            ++flash->phase;
            break;
        case 1:
            flash->size += 40;
            if (flash->alpha >= 8)
                flash->alpha -= 8;
        }
    }
    drawKaryuFlash(effect, flash);
}

void drawKaryuFlash(Karyu *effect, KaryuFlash *flash)
{
    int numScreens = 1, screen;
    if (!flash->phase)
        return;
    if (positionIsActive(&effect->center)) {
        if (gameFlags & SplitScreen)
            numScreens = 2;
        for (screen = 0; screen < numScreens; ++screen) {
            effectViewIndex = screen;
            renderKaryuFlash(effect, flash);
        }
    }
}

void renderKaryuFlash(Karyu *effect, KaryuFlash *flash)
{
    ApiMatrix view, world;
    ApiVector4 point(effect->center.x, -effect->center.y, effect->center.z, 1);
    int i;
    TexturedPoint fog[4];
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (i = 0; i < 4; ++i) {
        fog[i].x = effect->center.x;
        fog[i].y = -effect->center.y;
        fog[i].z = effect->center.z;
        fog[i].y += 6;
        switch (i) {
        case 0: fog[i].x -= flash->size; break;
        case 1: fog[i].z -= flash->size; break;
        case 2: fog[i].z += flash->size; break;
        case 3: fog[i].x += flash->size;
        }
    }
    fog[0].u = 128.0f / 256;
    fog[0].v = 32.0f / 256;
    fog[1].u = 128.0f / 256;
    fog[1].v = 64.0f / 256;
    fog[2].u = 160.0f / 256;
    fog[2].v = 32.0f / 256;
    fog[3].u = 160.0f / 256;
    fog[3].v = 64.0f / 256;
    fog[0].color = fog[1].color = fog[2].color = fog[3].color = (unsigned(flash->alpha) << 24) | 0x808080;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, view, point, fog, drawTextureQuad<BlendOne>, 6, return);
}
