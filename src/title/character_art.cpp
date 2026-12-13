#include "linkage.h"
#include "character_menu.h"

DATA_SECTION SceneFile selectionFiles[6] = {
    {"\\TDATA\\SELCHRJ.BIN;1", 432 * 2048},
    {"\\TDATA\\SELCHRE.BIN;1", 356 * 2048},
    {"\\TDATA\\SELCHRF.BIN;1", 361 * 2048},
    {"\\TDATA\\SELCHRG.BIN;1", 360 * 2048},
    {"\\TDATA\\SELCHRS.BIN;1", 360 * 2048},
    {"\\TDATA\\SELCHRI.BIN;1", 359 * 2048},
};

// Five texture pages, a model, its textures and the selection animation bank.
DATA_SECTION ArchiveEntry selectionPages[6][8] = {
    { // Japanese
        {0x000000, 0x0ecd0, 0x10480, 0},
        {0x014e40, 0x09d70, 0x10480, 0},
        {0x01ebb0, 0x07990, 0x10480, 0},
        {0x00ecd0, 0x06170, 0x10480, 0},
        {0x0aed50, 0x06550, 0x10480, 0},
        {0x040da0, 0x38fe0, 0xb7440, 0},
        {0x079d80, 0x34fd0, 0x41220, 0},
        {0x026540, 0x1a860, 0x2a540, 0},
    },
    { // English
        {0x000000, 0x0ecd0, 0x10480, 0},
        {0x014e40, 0x09410, 0x10480, 0},
        {0x01e250, 0x07990, 0x10480, 0},
        {0x00ecd0, 0x06170, 0x10480, 0},
        {0x0ab0e0, 0x06bb0, 0x10480, 0},
        {0x03d130, 0x38fe0, 0xb7440, 0},
        {0x076110, 0x34fd0, 0x41220, 0},
        {0x025be0, 0x17550, 0x25df0, 0},
    },
    { // French
        {0x000000, 0x0ecd0, 0x10480, 0},
        {0x014e40, 0x0a060, 0x10480, 0},
        {0x01eea0, 0x07990, 0x10480, 0},
        {0x00ecd0, 0x06170, 0x10480, 0},
        {0x0abd30, 0x083b0, 0x10480, 0},
        {0x03dd80, 0x38fe0, 0xb7440, 0},
        {0x076d60, 0x34fd0, 0x41220, 0},
        {0x026830, 0x17550, 0x25df0, 0},
    },
    { // German
        {0x000000, 0x0ecd0, 0x10480, 0},
        {0x014e40, 0x09b60, 0x10480, 0},
        {0x01e9a0, 0x07990, 0x10480, 0},
        {0x00ecd0, 0x06170, 0x10480, 0},
        {0x0ab830, 0x08020, 0x10480, 0},
        {0x03d880, 0x38fe0, 0xb7440, 0},
        {0x076860, 0x34fd0, 0x41220, 0},
        {0x026330, 0x17550, 0x25df0, 0},
    },
    { // Spanish
        {0x000000, 0x0ecd0, 0x10480, 0},
        {0x014e40, 0x09bc0, 0x10480, 0},
        {0x01ea00, 0x07990, 0x10480, 0},
        {0x00ecd0, 0x06170, 0x10480, 0},
        {0x0ab890, 0x08270, 0x10480, 0},
        {0x03d8e0, 0x38fe0, 0xb7440, 0},
        {0x0768c0, 0x34fd0, 0x41220, 0},
        {0x026390, 0x17550, 0x25df0, 0},
    },
    { // Italian
        {0x000000, 0x0ecd0, 0x10480, 0},
        {0x014e40, 0x09cd0, 0x10480, 0},
        {0x01eb10, 0x07990, 0x10480, 0},
        {0x00ecd0, 0x06170, 0x10480, 0},
        {0x0ab9a0, 0x07920, 0x10480, 0},
        {0x03d9f0, 0x38fe0, 0xb7440, 0},
        {0x0769d0, 0x34fd0, 0x41220, 0},
        {0x0264a0, 0x17550, 0x25df0, 0},
    },
};

DATA_SECTION SpriteTile selectionTiles[7] = {
    {0, 0, 255, 87, 209, 34, 74, 0xffe0},
    {0, 88, 215, 136, 48, 330, 74, 0xffe0},
    {0, 137, 143, 184, 438, 330, 74, 0xffe0},
    {0, 185, 151, 234, 262, 298, 74, 0xffe0},
    {0, 40, 127, 60, 192, 394, 7, 0xffe0},
    {0, 60, 127, 80, 320, 394, 7, 0xffe0},
    {0, 88, 256, 175, 231, 28, 75, 0xffe0},
};

DATA_SECTION SpriteTile japaneseNames[3] = {
    {0, 88, 127, 161, 80, 308, 74, 0xffe0},
    {0, 162, 137, 233, 438, 308, 74, 0xffe0},
    {128, 88, 255, 161, 262, 270, 74, 0xffe0},
};

DATA_SECTION unsigned nameColors[7] = {
    0xa5566fd2, 0x51a69fe1, 0x51699dff, 0x51ffda74, 0x80808080, 0x80808080, 0x804e4e4e
};

DATA_SECTION unsigned selectedColors[7] = {
    0xa5566fd2, 0x98a69fe1, 0xaf699dff, 0x87ffda74, 0x80808080, 0x80808080, 0x804e4e4e
};

DATA_SECTION SpriteRegion selectionHeading = {0, 0, 256, 88, 74};
DATA_SECTION SpritePlacement headingBounds = {157, 28, 325, 110, 1437};
DATA_SECTION SpriteRegion selectionGlow = {0, 88, 256, 88, 75};
DATA_SECTION SpritePlacement glowBounds = {124, 28, 392, 110, 1433};
DATA_SECTION SpriteRegion leftName = {0, 88, 100, 74, 20};
DATA_SECTION SpritePlacement leftBounds = {105, 325, 110, 81, 255};
DATA_SECTION SpriteRegion rightName = {0, 162, 138, 72, 20};
DATA_SECTION SpritePlacement rightBounds = {435, 328, 144, 75, 255};

// Two adjacent reference points have no remaining direct callers.
DATA_SECTION Vec4 selectionReference[2] = {{0, -212.2f, 4.7f, 1}, {0, -95.2f, 2.25f, 1}};
DATA_SECTION Vec4 headingAnchor = {0, -205.2f, -4, 1};
