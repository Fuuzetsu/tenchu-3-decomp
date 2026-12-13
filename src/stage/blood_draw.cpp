#include "blood_effects.h"
#include "blood_quad.h"
#include "linkage.h"
#include "screen.h"

#define MARK_U bloodU
#define MARK_V bloodV
#include "mark_uv.inl"

void drawBloodMark(BloodMarks *marks, BloodMark *mark)
{
    int numScreens = 1, screen;
    if (!positionIsActive(&mark->position))
        return;
    if (currentStage == 2 && (missionFlags & 1))
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        if (mark->phase)
            renderBloodMark(marks, mark);
    }
}

void renderBloodMark(BloodMarks *marks, BloodMark *mark)
{
    ApiMatrix viewMatrix, identityMatrix;
    ApiVector4 test(0, 0, 0, 1);
    int stain;
    TexturedPoint corners[4];
    int clipped[4];
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&identityMatrix);
    for (stain = 0; stain < 6; ++stain) {
#define SET_CORNER(n)                               \
        corners[n].x = mark->corners[stain][n].x;    \
        corners[n].y = -mark->corners[stain][n].y;   \
        corners[n].z = mark->corners[stain][n].z
        SET_CORNER(0);
        SET_CORNER(1);
        SET_CORNER(2);
        SET_CORNER(3);
#define TEXEL(table, n) (((table[n][mark->tile[stain]] >> 4) + 0.5f) / 256)
        corners[0].u = TEXEL(bloodU, 0);
        corners[1].u = TEXEL(bloodU, 1);
        corners[2].u = TEXEL(bloodU, 2);
        corners[3].u = TEXEL(bloodU, 3);
        corners[0].v = TEXEL(bloodV, 0);
        corners[1].v = TEXEL(bloodV, 1);
        corners[2].v = TEXEL(bloodV, 2);
        corners[3].v = TEXEL(bloodV, 3);
        if (stain < 3) {
            corners[0].color = corners[1].color = corners[2].color = corners[3].color =
                (unsigned(mark->alpha) << 24) | 0x400000;
        } else {
            corners[0].color = corners[1].color = corners[2].color = corners[3].color =
                (unsigned(mark->alpha) << 24) | 0x1a6868;
        }
        SUBMIT_BLOOD_QUAD(identityMatrix, stain < 3);
    }
}
