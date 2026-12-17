#include "game_math.h"
#include "linkage.h"

// Two runs of world positions follow the stage cloth directory.
// The Xbox loader reads its offsets directly from the model files.
DATA_SECTION float clothSites[3][3] = {
    {13898, -560, -7300},
    {13299, -559, -7300},
    {10508, -1166, -3314},
};

DATA_SECTION float extraClothSites[9][3] = {
    {11400, -292, -5200},
    {11400, -292, -6000},
    {10800, -292, -6500},
    {10800, -292, -7300},
    {11200, -292, -6800},
    {13050, -500, -4500},
    {10415, -542, -5119},
    {10915, -542, -5320},
    {13635, -691, -5096},
};

DATA_SECTION float clothParameters[4] = {0.1f, 0.6f, 0.8f, 0.5f};
DATA_SECTION int clothValue = 8;

// All sixteen displacements in the table after the breakable objects
// have the same vertical component. No live reference is known.
DATA_SECTION Vec4 breakableOffsets[16] = {
    {2, -5, 0, 1}, {-2, -5, 0, 1},
    {0, -5, 2, 1}, {0, -5, -2, 1},
    {2, -5, 2, 1}, {1, -5, 0, 1},
    {-1, -5, 0, 1}, {0, -5, 2, 1},
    {0, -5, -2, 1}, {1, -5, 2, 1},
    {2, -5, 0, 1}, {-2, -5, 0, 1},
    {0, -5, 1, 1}, {0, -5, -1, 1},
    {2, -5, 1, 1}, {-2, -5, -2, 1},
};
