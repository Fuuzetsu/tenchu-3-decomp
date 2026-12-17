#include "linkage.h"

// The four lists share the same five-slot format. Only the last entry
// distinguishes the third and fourth lists. No reader has been found
// to establish the meaning of the two signed bytes after each index.
struct PresetEntry {
    int index;
    signed char option, variant;
    short count;
};

struct TilePosition {
    int x, y, tile;
};

DATA_SECTION short presetOrder[4] = {2, 6, 9, 0};
DATA_SECTION short presetSelection[4] = {0, 2, 1, 0};

DATA_SECTION PresetEntry preset0[5] = {
    {3, 1, -1, 1}, {4, 1, -1, 1}, {5, 0, 1, 8},
    {6, 0, 0, 20}, {2, 0, -1, 1},
};

DATA_SECTION PresetEntry preset1[5] = {
    {8, 1, -1, 1}, {9, 1, -1, 1}, {10, 0, 1, 5},
    {11, 0, 0, 1}, {7, 0, -1, 1},
};

DATA_SECTION PresetEntry preset2[5] = {
    {13, 1, -1, 1}, {14, 1, -1, 1}, {15, 0, 1, 1},
    {16, 0, 0, 1}, {12, 0, -1, 1},
};

DATA_SECTION PresetEntry preset3[5] = {
    {13, 1, -1, 1}, {14, 1, -1, 1}, {15, 0, 1, 1},
    {16, 0, 0, 1}, {17, 0, -1, 1},
};

DATA_SECTION PresetEntry *presetLists[4] = {preset0, preset1, preset2, preset3};

// The row width of the remaining values is uncertain.
DATA_SECTION short presetValues[28] = {
    0, 0, 1, 20, 10, 0, 0, 0, 15, 15, 15, 0, 0, 0,
    15, 15, 15, 0, 5, 10, 15, 0, 0, 0, 15, 10, 5, 0
};

DATA_SECTION TilePosition upperItemTiles[7] = {
    {100, 151, 2}, {150, 151, 3}, {200, 151, 4}, {250, 151, 5},
    {300, 151, 6}, {350, 151, 7}, {400, 151, 8},
};

DATA_SECTION TilePosition lowerItemTiles[8] = {
    {100, 176, 9}, {150, 176, 10}, {200, 176, 11}, {250, 176, 12},
    {300, 176, 13}, {350, 176, 14}, {530, 140, 21}, {580, 125, 22},
};
