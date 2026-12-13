#include "linkage.h"
#include "mission_selection.h"

DATA_SECTION SpriteLayout missionLabels[20] = {
    {0, 0, 0xfff000, 0, 0, 640, 512, 37, 0x80808080, 0},
    {0, 0, 0xfff100, 0, 0, 640, 512, 36, 0x80808080, EnableBlend},
    {64, 28, 0xfff300, 0, 0, 256, 40, 38, 0x80808080, EnableBlend},
    {320, 28, 0xfff300, 0, 40, 256, 40, 38, 0x80808080, EnableBlend},
    {0, 0, 0xfff400, 0, 192, 88, 32, 38, 0x80808080, EnableBlend},
    {0, 0, 0xfff600, 128, 172, 48, 84, 38, 0x80808080, EnableBlend},
    {47, 260, 0xfffc00, 48, 0, 592, 160, 35, 0x80808080, EnableBlend},
    {0, 260, 0xfffd00, 0, 0, 48, 160, 35, 0x80808080, EnableBlend},
    {212, 322, 0xfffd00, 0, 112, 128, 20, 39, 0x80808080, EnableBlend},
    {206, 292, 0xfffe00, 0, 152, 100, 24, 39, 0x80808080, EnableBlend},
    {212, 322, 0xfffe00, 128, 112, 128, 20, 39, 0x80808080, EnableBlend},
    {340, 322, 0xfffe00, 0, 132, 128, 20, 39, 0x80808080, EnableBlend},
    {468, 322, 0xfffe00, 128, 132, 128, 20, 39, 0x80808080, EnableBlend},
    {192, 272, 0xfffe00, 0, 210, 32, 32, 39, 0x00808080, EnableBlend},
    {118, 272, 0xffff00, 128, 92, 20, 20, 39, 0x80808080, EnableBlend},
    {118, 389, 0xffff00, 148, 92, 20, 20, 39, 0x80808080, EnableBlend},
    {200, 356, 0xffff00, 168, 92, 20, 20, 39, 0x00808080, EnableBlend},
    {588, 356, 0xffff00, 188, 92, 20, 20, 39, 0x00808080, EnableBlend},
    {192, 394, 0xffff00, 0, 40, 128, 20, 7, 0x80808080, EnableBlend},
    {320, 394, 0xffff00, 0, 20, 128, 20, 7, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout missionMovie = {56, 292, 0xffff00, 0, 0, 144, 96, 0, 0x80808080, 0};

DATA_SECTION SpriteLayout missionNumbers[12] = {
    {306, 292, 0xfffe00, 0, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 20, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 40, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 60, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 80, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 100, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 120, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 140, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 160, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 180, 184, 22, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 200, 184, 20, 24, 39, 0x80808080, EnableBlend},
    {306, 292, 0xfffe00, 220, 184, 20, 24, 39, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout missionNames[3][12] = {
    { // Rikimaru
        {326, 286, 0xfffe00, 0, 0, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 36, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 72, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 0, 280, 36, 48, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 108, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 144, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 180, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 36, 280, 36, 48, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 216, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 252, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 288, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 288, 280, 36, 41, 0x80808080, EnableBlend},
    },
    { // Ayame
        {326, 286, 0xfffe00, 320, 216, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 0, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 36, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 180, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 72, 280, 36, 48, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 108, 280, 36, 48, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 108, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 144, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 252, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 72, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 288, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 288, 280, 36, 41, 0x80808080, EnableBlend},
    },
    { // Tesshu
        {326, 286, 0xfffe00, 0, 324, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 360, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 144, 280, 36, 48, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 180, 280, 36, 48, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 396, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 0, 396, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 360, 280, 36, 41, 0x80808080, EnableBlend},
        {326, 286, 0xfffe00, 320, 324, 280, 36, 41, 0x80808080, EnableBlend},
        {999, 999, 0xfffe00, 0, 0, 1, 1, 41, 0x80808080, EnableBlend},
        {999, 999, 0xfffe00, 0, 0, 1, 1, 41, 0x80808080, EnableBlend},
        {999, 999, 0xfffe00, 0, 0, 1, 1, 41, 0x80808080, EnableBlend},
        {999, 999, 0xfffe00, 0, 0, 1, 1, 41, 0x80808080, EnableBlend},
    },
};

DATA_SECTION SpriteLayout selectedRanks[6] = {
    {252, 362, 0xfffe00, 128, 160, 48, 4, 38, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 160, 128, 32, 38, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 128, 128, 128, 32, 38, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 128, 128, 32, 38, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 128, 80, 128, 48, 38, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 0, 80, 128, 48, 38, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout otherRanks[6] = {
    {252, 362, 0xfffe00, 128, 80, 48, 4, 39, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 80, 128, 32, 39, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 128, 48, 128, 32, 39, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 48, 128, 32, 39, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 128, 0, 128, 48, 39, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 0, 0, 128, 48, 39, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout selectedTesshuRanks[6] = {
    {252, 362, 0xfffe00, 128, 160, 48, 4, 38, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 80, 128, 32, 40, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 128, 48, 128, 32, 40, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 48, 128, 32, 40, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 128, 0, 128, 48, 40, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 0, 0, 128, 48, 40, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout otherTesshuRanks[6] = {
    {252, 362, 0xfffe00, 128, 80, 48, 4, 39, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 192, 128, 32, 40, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 128, 160, 128, 32, 40, 0x80808080, EnableBlend},
    {212, 348, 0xfffe00, 0, 160, 128, 32, 40, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 128, 112, 128, 48, 40, 0x80808080, EnableBlend},
    {212, 342, 0xfffe00, 0, 112, 128, 48, 40, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout missionRoutes[3][10] = {
    { // Rikimaru
        {422, 184, 0xfff200, 392, 309, 70, 35, 42, 0x80808080, EnableBlend},
        {217, 245, 0xfff210, 312, 0, 272, 35, 42, 0x80808080, EnableBlend},
        {196, 117, 0xfff220, 0, 0, 312, 115, 42, 0x80808080, EnableBlend},
        {390, 151, 0xfff220, 514, 171, 126, 77, 42, 0x80808080, EnableBlend},
        {310, 118, 0xfff230, 454, 192, 34, 86, 42, 0x80808080, EnableBlend},
        {225, 109, 0xfff240, 462, 301, 54, 31, 42, 0x80808080, EnableBlend},
        {194, 169, 0xfff250, 392, 284, 36, 25, 42, 0x80808080, EnableBlend},
        {158, 197, 0xfff250, 0, 268, 100, 18, 42, 0x80808080, EnableBlend},
        {77, 168, 0xfff260, 412, 234, 32, 40, 42, 0x80808080, EnableBlend},
        {116, 241, 0xfff270, 312, 32, 198, 97, 42, 0x80808080, EnableBlend},
    },
    { // Ayame
        {163, 161, 0xfff200, 277, 129, 209, 63, 42, 0x80808080, EnableBlend},
        {422, 184, 0xfff210, 392, 309, 70, 35, 42, 0x80808080, EnableBlend},
        {238, 119, 0xfff220, 0, 115, 277, 63, 42, 0x80808080, EnableBlend},
        {194, 169, 0xfff230, 392, 284, 36, 25, 42, 0x80808080, EnableBlend},
        {289, 121, 0xfff230, 0, 178, 219, 90, 42, 0x80808080, EnableBlend},
        {390, 151, 0xfff230, 510, 32, 126, 76, 42, 0x80808080, EnableBlend},
        {309, 119, 0xfff240, 392, 344, 56, 104, 42, 0x80808080, EnableBlend},
        {111, 90, 0xfff250, 476, 332, 164, 116, 42, 0x80808080, EnableBlend},
        {122, 235, 0xfff260, 584, 0, 48, 29, 42, 0x80808080, EnableBlend},
        {216, 268, 0xfff270, 510, 108, 115, 63, 42, 0x80808080, EnableBlend},
    },
    { // Tesshu
        {435, 156, 0xfff200, 568, 285, 63, 47, 42, 0x80808080, EnableBlend},
        {287, 177, 0xfff210, 219, 234, 193, 50, 42, 0x80808080, EnableBlend},
        {283, 120, 0xfff210, 219, 192, 227, 42, 42, 0x80808080, EnableBlend},
        {120, 151, 0xfff210, 0, 293, 392, 155, 42, 0x80808080, EnableBlend},
        {134, 208, 0xfff220, 565, 250, 43, 35, 42, 0x80808080, EnableBlend},
        {198, 168, 0xfff230, 448, 364, 13, 84, 42, 0x80808080, EnableBlend},
        {216, 169, 0xfff240, 516, 257, 49, 75, 42, 0x80808080, EnableBlend},
        {999, 999, 0xfff250, 0, 0, 1, 1, 42, 0x80808080, EnableBlend},
        {999, 999, 0xfff260, 0, 0, 1, 1, 42, 0x80808080, EnableBlend},
        {999, 999, 0xfff270, 0, 0, 1, 1, 42, 0x80808080, EnableBlend},
    },
};

// Positions are indexed by stage number, including the two bonus maps.
DATA_SECTION short missionMarkers[31][2] = {
    {320, 156}, {142, 98}, {512, 136}, {400, 82}, {188, 168},
    {210, 66}, {104, 136}, {304, 16}, {348, 154}, {348, 112},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {262, 102},
    {520, 48},
};
