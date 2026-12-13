#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"
#include "stage_dust.h"

extern int effectViewIndex;

void drawHitSpark(void *task)
{
    HitSpark *effect = (HitSpark *)task;
    int numScreens = 1;
    int screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderHitSpark(effect);
    }
}

void renderHitSpark(HitSpark *spark)
{
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    int i, lines;
    ScreenPoint v[2];
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (i = 0; i < 8; ++i) {
        center.x += spark->head[i].x;
        center.y += -spark->head[i].y;
        center.z += spark->head[i].z;
    }
    center /= 8;
    center.w = 1;
    apiTransform4(&center, &center, &view);
    if (rejectEffect(effectViewIndex, center))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(center.z);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    for (i = 0, lines = 0; i < 8; ++i) {
        if (!spark->phase[i])
            continue;
        if (!spark->remaining[i])
            continue;
        v[0].x = FLOAT_COMPONENT(spark->head[i].x);
        v[0].y = -spark->head[i].y;
        v[0].z = FLOAT_COMPONENT(spark->head[i].z);
        v[1].x = FLOAT_COMPONENT(spark->tail[i].x);
        v[1].y = -spark->tail[i].y;
        v[1].z = FLOAT_COMPONENT(spark->tail[i].z);
        v[0].color = ((unsigned)spark->alpha[i] << 24) | 0xff8850;
        v[1].color = 0xffe890;
        appendEffectPosition(v[0].x, v[0].y, v[0].z);
        appendEffectWord(v[0].color);
        appendEffectPosition(v[1].x, v[1].y, v[1].z);
        appendEffectWord(v[1].color);
        ++lines;
    }
    appendEffectWord(lines);
    endEffect();
}
