#include "tracked_effects.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"

void drawFuse(void *task)
{
    Fuse *emitter = (Fuse *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderFuse(emitter);
    }
}

void renderFuse(Fuse *fuse)
{
    ApiMatrix view, world;
    ApiVector4 center;
    int i, lines;
    ScreenPoint v[2];
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(0);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    for (i = 0, lines = 0; i < 20; ++i) {
        if (!fuse->phase[i])
            continue;
        if (fuse->alpha[i] <= 16)
            continue;
        v[0].x = FLOAT_COMPONENT(fuse->trail[i][0].x);
        v[0].y = -fuse->trail[i][0].y;
        v[0].z = FLOAT_COMPONENT(fuse->trail[i][0].z);
        v[1].x = FLOAT_COMPONENT(fuse->trail[i][3].x);
        v[1].y = -fuse->trail[i][3].y;
        v[1].z = FLOAT_COMPONENT(fuse->trail[i][3].z);
        v[0].color = v[1].color = (unsigned(fuse->alpha[i]) << 24) | 0xff8850;
        center.x = (v[0].x + v[1].x) / 2;
        center.y = (v[0].y + v[1].y) / 2;
        center.z = (v[0].z + v[1].z) / 2;
        center.w = 1;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(effectViewIndex, center))
            continue;
        appendEffectPosition(v[0].x, v[0].y, v[0].z);
        appendEffectWord(v[0].color);
        appendEffectPosition(v[1].x, v[1].y, v[1].z);
        appendEffectWord(v[1].color);
        ++lines;
    }
    appendEffectWord(lines);
    endEffect();
}
