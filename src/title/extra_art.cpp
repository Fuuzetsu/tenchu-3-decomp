#include "archive.h"
#include "linkage.h"
#include "sprite.h"

// These tables survive alongside the active preview, versus and title
// artwork. The retail code has no known references to them.
struct PreviewPage {
    int offset, size;
};

DATA_SECTION PreviewPage previewPages[15] = {
    {0x000000, 0x40420}, {0x040420, 0x40420}, {0x080840, 0x40420},
    {0x0c0c60, 0x40420}, {0x101080, 0x40420}, {0x1414a0, 0x40420},
    {0x1818c0, 0x40420}, {0x1c1ce0, 0x40420}, {0x202100, 0x40420},
    {0x242520, 0x40420}, {0x282940, 0x40420}, {0x2c2d60, 0x40420},
    {0x303180, 0x40420}, {0x3435a0, 0x40420}, {0x3839c0, 0x40420},
};

DATA_SECTION short previewSheetCounts[5] = {4, 5, 5, 5, 5};

DATA_SECTION ArchiveEntry bannerPages[3] = {
    {0, 0xd5b0, 0x46480, 0},
    {0x1d060, 0xca40, 0x46480, 0},
    {0xd5b0, 0xfab0, 0x46480, 0},
};

DATA_SECTION SpriteLayout bannerBackground = {
    0, 0, 0xfff000, 0, 0, 640, 448, 10, 0x80808080, 0
};

DATA_SECTION char gameModeNames[14][16] = {
    "SYS_INIT", "TITLE", "PRE_GAME", "GAME", "DEMO", "GAME_DEMO",
    "GAME_OVER", "PLAYER_SEL", "ITEM_SEL", "MISSION_SEL", "NARRATION",
    "RESULT", "SOFT_RESET", "EXIT"
};

DATA_SECTION int titlePositions[3][2] = {{240, 210}, {240, 230}, {240, 222}};

DATA_SECTION short resultTileOrigins[16][2] = {
    {0, 0}, {64, 0}, {128, 0}, {192, 0},
    {0, 64}, {64, 64}, {128, 64}, {192, 64},
    {0, 128}, {64, 128}, {128, 128}, {192, 128},
    {0, 192}, {64, 192}, {128, 192}, {192, 192},
};
