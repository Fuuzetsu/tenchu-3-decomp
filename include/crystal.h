#pragma once

#include "game_math.h"
#include "task.h"

struct Glisten : Task {
    Vec4 center, position;
    unsigned char material;
    float angle, core, rays;
    short timer, interval, delay, phase;
};

struct Crystals : Task {
    Vec4 center[30], position[30][1];
    float angle[30][1], core[30][1], rays[30][1];
    short timer[30][1], interval[30][1], phase[30][1];
};

extern Vec4 crystalSites[30];

Glisten *startGlisten();
void updateGlisten(void *data);
void drawGlisten(void *data);
void renderGlisten(Glisten *effect);

Crystals *startCrystals();
void updateCrystals(void *data);
void drawCrystals(void *data);
void renderCrystals(Crystals *effect);

struct WaterColumn {
    Vec4 position[20], velocity[20];
    short tile[20];
    float size[20];
    unsigned char alpha[20];
    short timer[20], phase[20];
};

struct WaterDrops : Task {
    const Vec4 *sites;
    const float *heights;
    Vec4 base[45];
    float height[45];
    short active[45];
    WaterColumn columns[45];
};

extern Vec4 waterDropSites[45];
extern float waterDropHeights[45];
WaterDrops *startWaterDrops();
void updateWaterDrops(void *data);
void drawWaterDrops(void *data);
void updateWaterColumn(WaterDrops *effect, WaterColumn *column, int site);
void drawWaterColumn(WaterDrops *effect, WaterColumn *column, int site);
void renderWaterColumn(WaterDrops *effect, WaterColumn *column, int site);

struct CrystalWind : Task {
    unsigned char unused20[0x30];
    Vec4 position[3][16];
    unsigned char unused350[0x300];
    short tile[3][16];
    float size[3][16];
    unsigned char alpha[3][16];
    short timer[3][16], phase[3][16];
};

extern Vec4 crystalWindSites[3], crystalWindMotion[3];
extern float crystalWindWidth[3], crystalWindHeight[3];
CrystalWind *startCrystalWind();
void updateCrystalWind(void *data);
void drawCrystalWind(void *data);
void renderCrystalWind(CrystalWind *effect);
