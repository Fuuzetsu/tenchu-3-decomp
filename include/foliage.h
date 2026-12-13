#pragma once

#include "wind.h"

struct CherryPetals : Task {
    Vec4 center, position[20], rotation[20], spin[20];
    unsigned char alpha[20];
};

struct MapleLeaves : Task {
    Vec4 center, position[20], rotation[20], spin;
    unsigned char alpha[20];
    short tile[20], phase[20];
};

struct MapleRegion {
    float minX, maxX, minY, maxY, minZ, maxZ;
};

extern MapleRegion mapleRegions[6];
int inMapleRegion(const Vec4 *position);

struct Stage6Wind : Task {
    unsigned char unused20[0xa0];
    Vec4 position[10][16];
    unsigned char unusedac0[0xa00];
    float size[10][16];
    unsigned char alpha[10][16];
    short timer[10][16], phase[10][16];
};

extern Vec4 stage6WindSites[10], stage6WindMotion[10];
extern float stage6WindWidth[10], stage6WindHeight[10];

CherryPetals *startCherryPetals();
void updateCherryPetals(void *data);
void drawCherryPetals(void *data);
void renderCherryPetals(CherryPetals *effect);
MapleLeaves *startMapleLeaves();
void updateMapleLeaves(void *data);
void drawMapleLeaves(void *data);
void renderMapleLeaves(MapleLeaves *effect);
Stage6Wind *startStage6Wind();
void updateStage6Wind(void *data);
void drawStage6Wind(void *data);
void renderStage6Wind(Stage6Wind *effect);
Wind *startStageWind(int stage);
