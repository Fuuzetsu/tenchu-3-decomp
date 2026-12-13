#include "effect_render.h"
#include "effect_vertices.h"
#include "draw_queue.h"
#include "paired_effect.h"
#include "controller.h"

extern int effectViewIndex;

#define VIEW_BOUNDS(v) \
    if (onlineSessionActive()) { \
        v[0].x = v[2].x = 0; \
        v[1].x = v[3].x = 640; \
    } else { \
        v[0].x = v[2].x = effectViewIndex * 320.0f; \
        v[1].x = v[3].x = (effectViewIndex + 1) * 320.0f; \
    } \
    v[0].y = v[1].y = 0; \
    v[2].y = v[3].y = 480

#define BACKGROUND_VERTEX(p) \
    appendEffectPosition((p).x, (p).y, (p).z); \
    appendEffectFloat((p).rhw); \
    appendEffectWord((p).color)

#define DRAW_TEXTURED_LAYER(blend, texture) \
    beginEffect(effectViewIndex); \
    appendEffectWord(EFFECT_ADDRESS(drawOrthoTexture<blend>)); \
    appendEffectFloat(0); \
    appendEffectWord(texture); \
    appendEffectWord(TextureFormat); \
    appendEffectWord(sizeof(TextureVertex)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_SCREEN_VERTEX); \
    endEffect()

void renderJointOverlay(PlayerJointEffect *mist)
{
    ApiMatrix world;
    ColorVertex background[4];
    TextureVertex v[4];
    int slot;
    apiIdentity(&world);
    VIEW_BOUNDS(background);
    background[0].z = background[1].z = background[2].z = background[3].z = 1;
    background[0].rhw = background[1].rhw = background[2].rhw = background[3].rhw = 1;
    background[0].color = background[1].color = background[2].color = background[3].color = 0xff000000;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS(drawOrthoColor<InverseSourceAlpha>));
    appendEffectFloat(0);
    appendEffectWord(ColorFormat);
    appendEffectWord(sizeof(ColorVertex));
    appendEffectMatrix(&world);
    APPEND_QUAD(background, BACKGROUND_VERTEX);
    endEffect();

    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.99999994f;
    v[0].v = v[1].v = 32.5f / 256;
    v[2].v = v[3].v = v[0].v + 31.0f / 256;
    // The task simulates twice as many sprites as the renderer visits.
    for (slot = 0; slot < 50; ++slot) {
        float x = cosine(mist->angle[slot]) * mist->size[slot];
        float y = sine(mist->angle[slot]) * mist->size[slot];
        v[0].x = mist->x[slot] - x;
        v[0].y = mist->y[slot] - y;
        v[1].x = mist->x[slot] + y;
        v[1].y = mist->y[slot] - x;
        v[2].x = mist->x[slot] - y;
        v[2].y = mist->y[slot] + x;
        v[3].x = mist->x[slot] + x;
        v[3].y = mist->y[slot] + y;
        if (!onlineSessionActive()) {
            if (effectViewIndex == 0) {
                if (v[0].x > 320 && v[1].x > 320 && v[2].x > 320 && v[3].x > 320)
                    continue;
            } else {
                if (v[0].x < 320 && v[1].x < 320 && v[2].x < 320 && v[3].x < 320)
                    continue;
            }
        }
        v[0].u = v[2].u = (mist->tile[slot] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(mist->alpha[slot] / 3) << 24) | 0x404040;
        DRAW_TEXTURED_LAYER(BlendOne, 6);
    }

    v[0].z = v[1].z = v[2].z = v[3].z = 0.99999988f;
    v[0].u = v[2].u = effectViewIndex * 0.5f - mist->scroll / 640.0f;
    v[1].u = v[3].u = (effectViewIndex + 1) * 0.5f - mist->scroll / 640.0f;
    v[0].v = v[1].v = 0;
    v[2].v = v[3].v = 1;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80606060;
    VIEW_BOUNDS(v);
    DRAW_TEXTURED_LAYER(InverseSourceAlpha, 244);
}
