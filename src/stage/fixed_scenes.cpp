#include "area_loading.h"
#include "linkage.h"
#include "model_frame.h"
#include "stage_control.h"
#include "stage_lights.h"

extern LightPreset stage12Lights[25];

DATA_SECTION Vec4 stage10Candles[] = {
    {352, -1640, -1265, 1}, {503, -1640, -1086, 1}, {642, -1640, -1258, 1}
};

DATA_SECTION Vec4 stage12Candles[] = {
    {2646, -600, -37, 1},     {2963, -406, -1069, 1},  {1814, -585, -1198, 1},
    {3350, -995, -2232, 1},   {2504, -1066, -1530, 1}, {1448, -414, -4381, 1}
};

// The visual centres sit 20 units below their light sources.
DATA_SECTION Vec4 stage12Torches[] = {
    {6386, -226, -3617, 1}, {6204, -226, -1984, 1}, {4803, -399, -2106, 1},
    {4469, -454, -1320, 1}, {4085, -175, -934, 1},  {4518, -335, -3061, 1},
    {3666, -454, -2287, 1}, {3281, -455, -2827, 1}, {2799, -455, -3702, 1},
    {684, -480, -446, 1},   {195, -477, -1479, 1},  {1018, -321, -2211, 1},
    {1901, -293, -3139, 1}, {666, -261, -3467, 1},  {441, -259, -4529, 1}
};

void placeCandles(const Vec4 *positions, int count)
{
    candles.count = (short)count;
    for (int i = 0; i < count; ++i)
        copyVector(&candles.positions[i], &positions[i]);
    createCandles(candles.positions, 0, &candles.count, candles.count, 1);
}

void placeTorches(const Vec4 *positions, int count, int firstLight)
{
    flames[0].count = (short)count;
    for (int i = 0; i < count; ++i) {
        copyVector(&flames[0].positions[i], &positions[i]);
        flameLights[0][i] = (short)(i + firstLight);
    }
    createTorches(flames[0].positions, flameLights[0], &flames[0].count, flames[0].count, 0x101);
    createFlameContact(flames[0].positions, flames[0].count);
}

#define LOAD_FIXED_AREA() \
    switch (stageLoadStep) { \
    case 200: \
        setAreaMeshNames(); \
    } \
    if (!loadInitialAreas()) \
        return 0

int initStage10()
{
    LOAD_FIXED_AREA();
    placeCandles(stage10Candles, 3);
    return 1;
}

int initStage11()
{
    LOAD_FIXED_AREA();
    return 1;
}

int initStage12()
{
    LOAD_FIXED_AREA();
    placeCandles(stage12Candles, 6);
    placeTorches(stage12Torches, 15, 10);
    return 1;
}
#undef LOAD_FIXED_AREA

void resetAreaDraws()
{
    for (int i = 0; i < 8; ++i)
        areaMeshes[i].drawn = 0;
}

void drawSingleArea(Vec4 *position)
{
    stageViewMode = 0;
    resetAreaDraws();
    if (areaDrawMeshes[0])
        submitModelNode(&areaDrawNodes[0], 0);
}

void drawStage12(Vec4 *position)
{
    stageViewMode = 0;
    resetAreaDraws();
    for (int i = 10; i < 25; ++i)
        loadLight(i, &stage12Lights[i]);
    if (areaDrawMeshes[0])
        submitModelNode(&areaDrawNodes[0], 0);
}
