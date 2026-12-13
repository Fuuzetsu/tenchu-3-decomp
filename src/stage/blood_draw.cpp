#include "blood_effects.h"
#include "blood_quad.h"
#include "linkage.h"
#include "screen.h"

// Three 16-texel tiles with four rotations per tile. Coordinates
// include the half-texel offset in the original fixed-point units.
DATA_SECTION unsigned short bloodU[4][12] = {
    {2312, 2312, 2552, 2552, 2056, 2056, 2296, 2296, 2312, 2312, 2552, 2552},
    {2312, 2552, 2552, 2312, 2056, 2296, 2296, 2056, 2312, 2552, 2552, 2312},
    {2552, 2312, 2312, 2552, 2296, 2056, 2056, 2296, 2552, 2312, 2312, 2552},
    {2552, 2552, 2312, 2312, 2296, 2296, 2056, 2056, 2552, 2552, 2312, 2312}
};
DATA_SECTION unsigned short bloodV[4][12] = {
    {520, 760, 760, 520, 776, 1016, 1016, 776, 776, 1016, 1016, 776},
    {760, 760, 520, 520, 1016, 1016, 776, 776, 1016, 1016, 776, 776},
    {520, 520, 760, 760, 776, 776, 1016, 1016, 776, 776, 1016, 1016},
    {760, 520, 520, 760, 1016, 776, 776, 1016, 1016, 776, 776, 1016}
};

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
