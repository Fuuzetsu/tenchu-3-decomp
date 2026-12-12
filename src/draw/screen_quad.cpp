#include "screen.h"
#include "draw_queue.h"
#include "effect_render.h"

void drawScreenQuad(int depth, unsigned color, int blend, int option)
{
    ApiMatrix transform;
    ColorVertex v[4];
    apiIdentity(&transform);
    v[0].x = v[2].x = 0.0f;
    v[1].x = v[3].x = 640.0f;
    v[0].y = v[1].y = 0.0f;
    v[2].y = v[3].y = 480.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 1.0f - depth / 16777215.0f;
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = color;
    beginEffect(0);
    if (blend)
        appendEffectWord(EFFECT_ADDRESS(drawOrthoColor<BlendOne>));
    else
        appendEffectWord(EFFECT_ADDRESS(drawOrthoColor<InverseSourceAlpha>));
    appendEffectFloat(10000000.0f);
    appendEffectWord(ColorFormat);
    appendEffectWord(sizeof(ColorVertex));
    appendEffectMatrix(&transform);
#define APPEND_CORNER(i)                               \
    appendEffectPosition(v[i].x, v[i].y, v[i].z);      \
    appendEffectFloat(v[i].rhw);                       \
    appendEffectWord(v[i].color)
    APPEND_CORNER(0);
    APPEND_CORNER(1);
    APPEND_CORNER(2);
    APPEND_CORNER(3);
    endEffect();
}
