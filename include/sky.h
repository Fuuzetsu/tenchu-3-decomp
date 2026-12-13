#pragma once

#include "game_math.h"
#include "task.h"

struct SkyPreset {
    short repeatU, repeatV;
    float rotation, height;
    unsigned innerColor, outerColor;
    float scroll, secondScroll, unknown1c, alternateHeight;
    unsigned char flags;
};

struct LandscapePreset {
    int offset, height, width, horizon;
    unsigned color;
    unsigned char textures, rows;
    signed char repeats, alternateTexture;
    unsigned char flags;
};

struct SkyDome : Task {
    int degrees;
    float offset, secondOffset;
    int ticks;
};

struct SkyRegion {
    float x, radiusSquared, z;
    int end;
};

extern SkyRegion stage4SkyRegions[4];
extern SkyPreset skyPresets[39];
extern LandscapePreset landscapePresets[36];
extern signed char stageSkies[3][31][4], stageLandscapes[3][31][4];
extern int skyIndex, landscapeIndex, skyVariant, skyReady, landscapeActive;
extern SkyDome *skyDome;
extern float skyOffset, secondSkyOffset;

int insideSkyRegion(const SkyRegion *regions, const Vec4 *position);
int skyVisibility(int stage, int check);
void startSky();
void startSkyPreset(int preset);
void selectSky(int index);
void stopSky();
void updateSky(void *task);
void setSkyOffsets(float offset, float second);
void startLandscape();
void updateLandscape(void *task);
void selectLandscape(int index);

void buildSkyGrid();
void buildSkyRings();
