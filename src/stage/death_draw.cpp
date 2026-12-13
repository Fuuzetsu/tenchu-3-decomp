#include "blood_effects.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"
#include "stage_props.h"

extern int effectViewIndex;

int showGroundMarks()
{
    if ((missionFlags & 1) && stageLayout == 1 && currentStage == 9 && stageEventIndex == 3)
        return 0;
    return 1;
}

void drawDeathEffect(void *task)
{
    DeathEffect *effect = (DeathEffect *)task;
    int numScreens = 1, screen;
    if (!positionIsActive(&effect->position))
        return;
    if (!showGroundMarks())
        return;
    if (currentStage == 2 && (missionFlags & 1))
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderDeathEffect(effect);
    }
}

void renderDeathEffect(DeathEffect *effect)
{
    ApiMatrix projection, identityMatrix;
    ApiVector4 test(0, 0, 0, 1);
    int stain;
    TexturedPoint corners[4];
    int clipped[4];

    effectView(effectViewIndex, &projection);
    apiIdentity(&identityMatrix);
    for (stain = 0; stain < 5; ++stain) {
#define STAIN_CORNER(n, column, row)                                  \
        corners[n].x = effect->corners[stain][n].x;                    \
        corners[n].y = -(effect->corners[stain][n].y - 5);             \
        corners[n].z = effect->corners[stain][n].z;                    \
        corners[n].u = (column) * 0.125f;                             \
        corners[n].v = row
        STAIN_CORNER(0, effect->tile[stain], 0.875f);
        STAIN_CORNER(1, effect->tile[stain] + 1, 0.875f);
        STAIN_CORNER(2, effect->tile[stain], 1);
        STAIN_CORNER(3, effect->tile[stain] + 1, 1);
        if (stain < 3) {
            corners[0].color = corners[1].color = corners[2].color = corners[3].color =
                (unsigned(effect->alpha * 2) << 24) | 0x301414;
        } else {
            corners[0].color = corners[1].color = corners[2].color = corners[3].color =
                (unsigned(effect->alpha * 2) << 24) | 0x142323;
        }

#define CHECK_CORNER(n)                                              \
        test.x = FLOAT_COMPONENT(corners[n].x);                       \
        test.y = FLOAT_COMPONENT(corners[n].y);                       \
        test.z = FLOAT_COMPONENT(corners[n].z);                       \
        test.w = 1;                                                   \
        apiTransform4(&test, &test, &identityMatrix);                 \
        apiTransform4(&test, &test, &projection);                     \
        clipped[n] = rejectEffect(effectViewIndex, test)
        CHECK_CORNER(0);
        CHECK_CORNER(1);
        CHECK_CORNER(2);
        CHECK_CORNER(3);
        if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
            continue;

        beginEffect(effectViewIndex);
        if (stain < 3)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        else
            appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));
        appendEffectFloat(test.z);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&identityMatrix);
        APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
