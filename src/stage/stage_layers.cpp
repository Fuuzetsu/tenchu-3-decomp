#include "linkage.h"
#include "stage.h"
#include "stage_layers.h"

#define DEFAULT_LAYERS {{0x60808080, 0x40808080}, {0.0032f, 0.0016f}, {1, 1, 1, 1}, 32}

DATA_SECTION StageLayerPreset stageLayerPresets[28] = {
    {{0x5d808080, 0xffc8c6c7}, {0.0032f, 0.0016f}, {1, 1, 1, 1}, 128},
    {{0x2fafffff, 0x71b4ffff}, {0.0030f, 0.0007f}, {1, 4, 1, 4}, 128},
    {{0x4c96ff9c, 0x31ffffff}, {0.0012f, -0.0006f}, {1, 1, 1, 1}, 32},
    {{0x7f647372, 0x785a605e}, {0.0032f, 0.0007f}, {1, 1, 1, 1}, 32},
    {{0x3e808080, 0x40808080}, {0.0016f, 0.0008f}, {1, 1, 1, 1}, 0},
    {{0x4b808080, 0x96808080}, {0.0050f, -0.0050f}, {1, 1, 1, 2}, 128},
    {{0x400038ff, 0x853653ff}, {0.0003f, -0.0003f}, {1, 1, 1, 1}, 32},
    {{0x5c805c5c, 0x7d44803e}, {0.0024f, 0.0016f}, {1, 1, 1, 1}, 32},
    DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS,
    DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS,
    DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS,
    DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS,
    DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS, DEFAULT_LAYERS,
};

// Indices 28 through 30 have only color pairs here. The Tesshu
// scene requests 28, and stage numbers 5 and 6 map to 29 and 30.
DATA_SECTION LayerColors extraLayerColors[3] = {
    {0x80808080, 0xff020406},
    {0x80808080, 0xff04040a},
    {0x80808080, 0xff04040a},
};

DATA_SECTION signed char stageLayerIndices[32] = {
     0,  1,  2,  3,  4, 29, 30,  6,  8,  9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27,  0,  0,  0,  0,
};
DATA_SECTION StageLayerState stageLayerState = {};

void resetStageLayers()
{
    stageLayerState.explicitPreset = 0;
    stageLayerState.preset = stageLayerIndices[currentStage];
    stageLayerState.offset[0] = 0;
    stageLayerState.offset[1] = 0;
    stageLayerState.phase[0] = 0;
    stageLayerState.phase[1] = 0;
}

void selectStageLayers(int preset)
{
    stageLayerState.explicitPreset = 1;
    stageLayerState.preset = preset;
    stageLayerState.offset[0] = 0;
    stageLayerState.offset[1] = 0;
    stageLayerState.phase[0] = 0;
    stageLayerState.phase[1] = 0;
}
