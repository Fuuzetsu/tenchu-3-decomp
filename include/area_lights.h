#pragma once

#include "model_frame.h"
#include "stage_lights.h"

struct Stage4Group {
    unsigned char mask;
    int first, second;
    StageDrawNode nodes[2];
};

extern Stage4Group stage4Groups[2];
extern int stage4GroupCount;

struct AreaLightGroup {
    int count;
    LightPreset *presets;
};

void selectAreaLights(AreaLights *list, const Vec4 *focus, const AreaLightGroup *group);
void applyAreaLights();

struct AreaLightSet {
    int count;
    unsigned char groups[4];
};

extern AreaLightGroup stage0LightGroups[1];
extern AreaLightSet stage0LightSets[1];
extern AreaLightGroup stage16LightGroup;
extern AreaLightGroup stage1LightGroups[3];
extern AreaLightSet stage1LightSets[2];
extern AreaLightGroup stage2LightGroups[12];
extern AreaLightSet stage2LightSets[24];
extern AreaLightGroup stage3LightGroups[15];
extern AreaLightSet stage3LightSets[28];
extern AreaLightGroup stage4LightGroups[6];
extern AreaLightSet stage4LightSets[16];
extern AreaLightGroup stage5LightGroups[11];
extern AreaLightSet stage5LightSets[18];
extern AreaLightGroup stage6LightGroups[11];
extern AreaLightSet stage6LightSets[21];
extern AreaLightGroup stage7LightGroups[14];
extern AreaLightSet stage7LightSets[22];
extern AreaLightGroup stage8LightGroups[9];
extern AreaLightSet stage8LightSets[12];
extern AreaLightGroup stage9LightGroups[9];
extern AreaLightSet stage9LightSets[10];
extern AreaLightGroup stage17LightGroups[4];
extern AreaLightSet stage17LightSets[2];
extern AreaLightGroup stage29LightGroups[2];
extern AreaLightSet stage29LightSets[2];
extern AreaLightGroup stage30LightGroups[3];
extern AreaLightSet stage30LightSets[3];
