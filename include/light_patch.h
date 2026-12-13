#pragma once

#include "stage.h"

struct RaisedArea {
    float minX, maxX, minY, maxZ, minZ;
};

extern RaisedArea stage3RaisedAreas[3];

// Corners are stored in triangle strip order.
struct LightPatch {
    int minY, maxY;
    Vec4 corners[4];
};

int projectHeight(Vec4 *point, const Vec4 *a, const Vec4 *b, const Vec4 *c);
void edgeSign(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *position);
int lightPatchTriangle(const LightPatch *patch, const Vec4 *position);
int inSlopedLightPatch(const LightPatch *patch, const Vec4 *position);
int inRectLightPatch(const LightPatch *patch, const Vec4 *position);

// Patch data
extern LightPatch stage0Patches[7];
extern LightPatch stage1Patches[37];
extern LightPatch stage2Patches[1];
extern LightPatch stage3Patches[11];
extern LightPatch stage4Patches[1];
extern LightPatch stage5Patches[27];
extern LightPatch stage6Patches[1];
extern LightPatch stage7Patches[7];
extern LightPatch stage17Patches[2];
extern LightPatch stage26Patches[10];

int stage0Lighting(Actor *actor);
int stage1Lighting(Actor *actor);
int stage2Lighting(Actor *actor);
int stage3Lighting(Actor *actor);
int stage4Lighting(Actor *actor);
int stage5Lighting(Actor *actor);
int stage6Lighting(Actor *actor);
int stage7Lighting(Actor *actor);
int stage17Lighting(Actor *actor);
int stage26Lighting(Actor *actor);
int alwaysAlternateLighting(Actor *actor);
