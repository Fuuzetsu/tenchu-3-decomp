#include "arm_effect.h"
#include "cut_quad.h"
#include "screen.h"

extern int effectViewIndex;

#define ARM_SPARK
#define ARC_OWNER ArmSpark
#define ARC_COLOR 0x505080
#define ARC_RADIUS 20
#define DRAW_LINES renderArmArcs
#define DRAW_POINTS renderArmPoints
#define LAYER ArmArcs
#include "magic_arcs.inl"

void drawArmLoops(ArmEffect *effect, ArmLoops *bolt)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderArmLoops(effect, bolt);
        renderArmGlints(effect, bolt, i);
    }
}

void renderArmLoops(ArmEffect *effect, ArmLoops *bolt)
{
#define LINE_COLOR(a) \
    ((unsigned(a) << 24) | ((effect->color & 0xff0000) >> 16) | \
     (effect->color & 0xff00) | ((effect->color & 0xff) << 16))
#include "orbit_lines.inl"
}

void renderArmGlints(ArmEffect *effect, ArmLoops *bolt, int screen)
{
    enum { glintColor = 0x04001e8c };
#include "orbit_points.inl"
}

void drawArmStreaks(ArmEffect *effect, ArmStreaks *streaks)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderArmStreaks(effect, streaks);
    }
}

void renderArmStreaks(ArmEffect *effect, ArmStreaks *streaks)
{
    ApiMatrix base;
    int k, lineCount;
    apiIdentity(&base);
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(0);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&base);
    for (k = 0, lineCount = 0; k < 8; ++k) {
        if (!streaks->life[k])
            continue;
        ScreenPoint line[2];
        line[0].x = FLOAT_COMPONENT(streaks->ends[k][0].x);
        line[1].x = FLOAT_COMPONENT(streaks->ends[k][1].x);
        line[0].y = -streaks->ends[k][0].y;
        line[1].y = -streaks->ends[k][1].y;
        line[0].z = FLOAT_COMPONENT(streaks->ends[k][0].z);
        line[1].z = FLOAT_COMPONENT(streaks->ends[k][1].z);
        line[0].color = line[1].color = (unsigned(streaks->alpha[k]) << 24) | 0x6c581e;
        APPEND_SOLID_VERTEX(line[0]);
        APPEND_SOLID_VERTEX(line[1]);
        ++lineCount;
    }
    appendEffectWord(lineCount);
    endEffect();
}
