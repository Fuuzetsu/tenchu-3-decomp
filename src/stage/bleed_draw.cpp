#include "bleed.h"
#include "blood_quad.h"
#include "screen.h"
#include "view.h"

void drawBleedStrip(Bleed *emitter, BleedStrip *strip)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderBleedStrip(emitter, strip, screen);
}

void drawBleedDrops(Bleed *emitter, BleedDrops *drops)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderBleedDrops(emitter, drops, screen);
}

void renderBleedStrip(Bleed *emitter, BleedStrip *strip, int screen)
{
    float length = strip->timer + 5.0f;
    ApiMatrix viewMatrix, identityMatrix;
    ApiVector4 test(0, 0, 0, 1);
    TexturedPoint corners[4];
    Vec4 origin, side;
    effectView(screen, &viewMatrix);
    apiIdentity(&identityMatrix);
    if (!strip->phase)
        return;
    if (!strip->timer)
        return;
    if (!strip->alpha)
        return;
    corners[0].u = corners[2].u = 0.5f / 256;
    corners[1].u = corners[3].u = 31.5f / 256;
    corners[0].v = corners[1].v = 32.5f / 256;
    corners[2].v = corners[3].v = 63.5f / 256;
    if (emitter->flags & 5)
        length *= 0.2f;
    zeroVector(&origin);
    if (screen == 0)
        subtractVector(&side, &primaryCamera->target, &primaryCamera->eye);
    else
        subtractVector(&side, &secondaryCamera->target, &secondaryCamera->eye);
    triangleNormal(&side, &origin, &emitter->direction, &side);
    scaleXYZ(&side, &side, length);

    test = ApiVector4(0, 0, 0, 1);
    int i;
    Vec4 transformed;
    int clipped[4];
    for (i = 0; i < 4; ++i) {
        if (i % 2)
            addVector(&transformed, &strip->corners[i], &side);
        else
            subtractVector(&transformed, &strip->corners[i], &side);
        corners[i].x = FLOAT_COMPONENT(transformed.x);
        corners[i].y = 0.0f - transformed.y;
        corners[i].z = FLOAT_COMPONENT(transformed.z);
        CHECK_EFFECT_CORNER(i, identityMatrix, screen);
    }
    corners[0].color = corners[1].color = corners[2].color = corners[3].color =
        (unsigned(strip->alpha * 2) << 24) | 0x600000;
    if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
        return;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    appendEffectFloat(test.z);
    appendEffectWord(2);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&identityMatrix);
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
    endEffect();
}

void renderBleedDrops(Bleed *emitter, BleedDrops *drops, int screen)
{
    ApiMatrix viewMatrix, inverseView;
    ApiVector4 test;
    TexturedPoint corners[4];
    int particle;
    effectView(screen, &viewMatrix);
    apiInverse(&inverseView, 0, &viewMatrix);
    inverseView.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    for (particle = 0; particle < 10; ++particle) {
        if (!drops->phase[particle])
            continue;
        if (!drops->timer[particle])
            continue;
        if (!drops->alpha[particle])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        inverseView.rows[3].x = FLOAT_COMPONENT(drops->position[particle].x);
        inverseView.rows[3].y = -drops->position[particle].y;
        inverseView.rows[3].z = FLOAT_COMPONENT(drops->position[particle].z);
        corners[0].x = -drops->size[particle];
        corners[0].y = -drops->size[particle];
        corners[1].x = FLOAT_COMPONENT(drops->size[particle]);
        corners[1].y = -drops->size[particle];
        corners[2].x = -drops->size[particle];
        corners[2].y = FLOAT_COMPONENT(drops->size[particle]);
        corners[3].x = FLOAT_COMPONENT(drops->size[particle]);
        corners[3].y = FLOAT_COMPONENT(drops->size[particle]);
        corners[0].u = corners[2].u = (drops->tile[particle] * 32.0f + 0.5f) / 256;
        corners[1].u = corners[3].u = corners[0].u + 31.0f / 256;
        if (particle < 2)
            corners[0].v = corners[1].v = 32.5f / 256;
        else
            corners[0].v = corners[1].v = 0.5f / 256;
        corners[2].v = corners[3].v = corners[0].v + 31.0f / 256;
        corners[0].color = corners[1].color = corners[2].color = corners[3].color =
            (unsigned(drops->alpha[particle] * 2) << 24) | 0x600000;
        int clipped[4];
        CHECK_EFFECT_CORNER(0, inverseView, screen);
        CHECK_EFFECT_CORNER(1, inverseView, screen);
        CHECK_EFFECT_CORNER(2, inverseView, screen);
        CHECK_EFFECT_CORNER(3, inverseView, screen);
        if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(test.z);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&inverseView);
        APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
