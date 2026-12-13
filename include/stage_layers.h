#pragma once

// The two reset paths select the preset. The role of the adjacent
// color and rate tables is inferred from their layout.
struct LayerColors {
    unsigned first, second;
};

struct StageLayerPreset {
    LayerColors colors;
    float rate[2];
    unsigned char scale[4];
    int parameter;
};

struct StageLayerState {
    int preset;
    float offset[2];
    unsigned char unused0c, explicitPreset, unused0e[2];
    unsigned char phase[2];
};

extern StageLayerPreset stageLayerPresets[28];
extern LayerColors extraLayerColors[3];
extern signed char stageLayerIndices[32];
extern StageLayerState stageLayerState;

void resetStageLayers();
void selectStageLayers(int preset);
