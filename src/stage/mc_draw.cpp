#include "cut_quad.h"
#include "mc_gun.h"
#include "screen.h"

extern int effectViewIndex;

void drawMcGunTrail(McGun *effect, McGunTrail *trail)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderMcGunTrail(effect, trail);
    }
}

void drawMcSparks(void *data)
{
    McSparks *current = (McSparks *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderMcSparks(current);
    }
}

void drawMcFlash(void *data)
{
    McFlash *current = (McFlash *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderMcFlash(current, i);
    }
}

void drawMcSmoke(void *data)
{
    McSmoke *current = (McSmoke *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderMcSmoke(current, i);
}

void drawMcGas(void *data)
{
    McGas *current = (McGas *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderMcGas(current, i);
}

#define BEGIN_MC_LINES() \
    apiIdentity(&world); \
    line[1].color = 0xff9000; \
    beginEffect(effectViewIndex); \
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>))); \
    appendEffectFloat(0); \
    appendEffectWord(WorldColorFormat); \
    appendEffectWord(sizeof(ScreenPoint)); \
    appendEffectMatrix(&world)

#define APPEND_MC_LINE(from, to, alpha) \
    line[0].x = FLOAT_COMPONENT((from).x); \
    line[0].y = -(from).y; \
    line[0].z = FLOAT_COMPONENT((from).z); \
    line[1].x = FLOAT_COMPONENT((to).x); \
    line[1].y = -(to).y; \
    line[1].z = FLOAT_COMPONENT((to).z); \
    line[0].color = (unsigned(alpha) << 24) | 0xff9000; \
    APPEND_SOLID_VERTEX(line[0]); \
    APPEND_SOLID_VERTEX(line[1])

void renderMcGunTrail(McGun *effect, McGunTrail *trail)
{
    ApiMatrix world;
    ScreenPoint line[2];
    BEGIN_MC_LINES();
    int count = 0;
    for (int i = 0; i < 10; ++i) {
        if (trail->phase[i] < 2)
            continue;
        if (!trail->alpha[i])
            continue;
        APPEND_MC_LINE(trail->position[i], trail->previous[i], trail->alpha[i]);
        ++count;
    }
    appendEffectWord(count);
    endEffect();
}

void renderMcSparks(McSparks *sparks)
{
    ApiMatrix world;
    ScreenPoint line[2];
    BEGIN_MC_LINES();
    int i = 0;
    int drawn = 0;
    for (; i < 10; ++i) {
        if (!sparks->alpha[i])
            continue;
        APPEND_MC_LINE(sparks->start[i], sparks->end[i], sparks->alpha[i]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}

void renderMcFlash(McFlash *effect, int view)
{
#define MC_FLASH
#define MC_BLEND BlendOne
#include "mc_sprite.inl"
}

void renderMcSmoke(McSmoke *effect, int view)
{
#define MC_BLEND InverseSourceAlpha
#include "mc_sprite.inl"
}

void renderMcGas(McGas *effect, int view)
{
    // Gas animates eight slots but shares the smoke renderer's six-slot loop.
#define MC_BLEND BlendOne
#include "mc_sprite.inl"
}
