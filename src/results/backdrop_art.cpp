#include "result_task.h"
#include "linkage.h"

// The non-Tesshu rank-one scene has its own model task.
DATA_SECTION TaskCallback resultBackgrounds[5] = {
    showTesshuBackdrop, showStageBackdrop, showStageBackdrop, showStageBackdrop, showMasterBackdrop,
};

DATA_SECTION SpriteLayout tesshuBackdrop[3] = {
    {0, 0, 0xff0000, 0, 0, 640, 448, 179, 0x80808080, 0},
    {0, -448, 0xff1000, 0, 0, 640, 448, 177, 0x80808080, EnableBlend},
    {0, 0, 0xff1000, 0, 0, 640, 448, 178, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout stageBackdrop[16] = {
    {0, 44, 0xff0000, 0, 0, 256, 256, 53, 0x80808080, 0},
    {256, 44, 0xff0000, 0, 0, 256, 256, 54, 0x80808080, 0},
    {512, 44, 0xff0000, 0, 0, 256, 256, 55, 0x80808080, 0},
    {768, 44, 0xff0000, 0, 0, 256, 256, 56, 0x80808080, 0},
    {1024, 44, 0xff0000, 0, 0, 256, 256, 57, 0x80808080, 0},
    {0, 300, 0xff0000, 0, 0, 256, 104, 58, 0x80808080, 0},
    {256, 300, 0xff0000, 0, 104, 256, 104, 58, 0x80808080, 0},
    {512, 300, 0xff0000, 0, 0, 256, 104, 59, 0x80808080, 0},
    {768, 300, 0xff0000, 0, 104, 256, 104, 59, 0x80808080, 0},
    {1024, 300, 0xff0000, 0, 0, 256, 104, 60, 0x80808080, 0},
    // Portrait tiles enter from the right.
    {0, 0, 0xff1000, 0, 0, 256, 256, 61, 0x80808080, EnableBlend},
    {256, 0, 0xff1000, 0, 0, 256, 256, 62, 0x80808080, EnableBlend},
    {512, 0, 0xff1000, 0, 0, 128, 256, 63, 0x80808080, EnableBlend},
    {0, 256, 0xff1000, 0, 0, 256, 192, 64, 0x80808080, EnableBlend},
    {256, 256, 0xff1000, 0, 0, 256, 192, 65, 0x80808080, EnableBlend},
    {512, 256, 0xff1000, 128, 0, 128, 192, 63, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout masterBackdrop = {0, 0, 0xff2000, 0, 0, 640, 448, 52, 0x80808080, EnableBlend};
