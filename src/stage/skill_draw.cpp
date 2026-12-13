#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"
#include "skill_effects.h"
#include "stealth_gauge.h"

extern int effectViewIndex;

#define APPEND_SOLID_VERTEX(p) \
    appendEffectPosition((p).x, (p).y, (p).z); \
    appendEffectWord((p).color)

void drawRfsCharge(void *task)
{
    RfsCharge *charge = (RfsCharge *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderRfsCharge(charge, screen);
}

void drawSkillGlyphs(void *task)
{
    SkillGlyphs *marks = (SkillGlyphs *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderSkillGlyphs(marks, screen);
}

void drawDashDust(void *task)
{
    DashDust *dirt = (DashDust *)task;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (dirt->phase > 2)
            renderDashDust(dirt, i);
    }
}

void drawRfsDash(void *task)
{
    RfsDash *echo = (RfsDash *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderRfsDash(echo);
    }
}

void renderRfsDash(RfsDash *dash)
{
    ApiMatrix view, world;
    ApiVector4 center;
    ScreenPoint points[4];
    int slot;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (slot = 0; slot < 10; ++slot) {
        points[0].x = FLOAT_COMPONENT(dash->position[slot].x);
        points[0].y = -dash->position[slot].y;
        points[0].z = FLOAT_COMPONENT(dash->position[slot].z);
        points[1].x = FLOAT_COMPONENT(dash->position[slot].x);
        points[1].y = -dash->position[slot].y;
        points[1].z = FLOAT_COMPONENT(dash->position[slot].z);
        points[1].y -= 10;
        points[2].x = FLOAT_COMPONENT(dash->tail[slot].x);
        points[2].y = -dash->tail[slot].y;
        points[2].z = FLOAT_COMPONENT(dash->tail[slot].z);
        points[3].x = FLOAT_COMPONENT(dash->tail[slot].x);
        points[3].y = -dash->tail[slot].y;
        points[3].z = FLOAT_COMPONENT(dash->tail[slot].z);
        points[3].y -= 10;
        center.x = (points[0].x + points[1].x + points[2].x + points[3].x) / 4;
        center.y = (points[0].y + points[1].y + points[2].y + points[3].y) / 4;
        center.z = (points[0].z + points[1].z + points[2].z + points[3].z) / 4;
        center.w = 1;
        points[0].color = points[1].color = (unsigned(dash->alpha[slot] / 2) << 24) | 0x808080;
        points[2].color = points[3].color = 0x808080;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(effectViewIndex, center))
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>)));
        appendEffectFloat(center.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(points, APPEND_SOLID_VERTEX);
        endEffect();
    }
}

#define CHARGE
void renderRfsCharge(RfsCharge *effect, int screen)
#include "skill_sprite.inl"

#define GLYPHS
void renderSkillGlyphs(SkillGlyphs *effect, int screen)
#include "skill_sprite.inl"

#define DUST
void renderDashDust(DashDust *effect, int screen)
#include "skill_sprite.inl"
