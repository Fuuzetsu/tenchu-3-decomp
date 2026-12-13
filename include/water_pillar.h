#pragma once

#include "waterfall.h"

struct WaterfallSpray : Task {
    Vec4 position[100], velocity[100];
    short tile[100];
    float size[100];
    unsigned char alpha[100];
    short timer[100], phase[100];
};

Task *createWaterfallSpray();
void updateWaterfallSpray(void *data);
void drawWaterfallSpray(void *data);
void renderWaterfallSpray(WaterfallSpray *effect);

struct PillarJets {
    Vec4 position[32], base[32], velocity[32];
    short tile[32];
    float size[32];
    unsigned char alpha[32];
    short timer[32], phase[32];
};

struct PillarSpray {
    Vec4 position[32], velocity[32];
    short tile[32];
    float size[32];
    unsigned char alpha[32];
    short timer[32], phase[32];
};

struct WaterPillar : Task {
    Vec4 center;
    short unused30, life;
    PillarJets jets;
    PillarSpray spray;
};

struct PillarRings;
Task *createWaterPillar(const Vec4 *position);
void updateWaterPillar(void *data);
void drawWaterPillar(void *data);
void updatePillarJets(WaterPillar *pillar, PillarJets *jets);
void drawPillarJets(WaterPillar *pillar, PillarJets *jets);
void renderPillarJets(WaterPillar *pillar, PillarJets *jets);
void updatePillarSpray(WaterPillar *pillar, PillarSpray *spray);
void drawPillarSpray(WaterPillar *pillar, PillarSpray *spray);
void renderPillarSpray(WaterPillar *pillar, PillarSpray *spray);
PillarRings *createPillarRings(const Vec4 *position);

struct PillarRings : Task {
    Vec4 center, position[3], corners[3][4];
    float size[3];
    unsigned char alpha[3];
    short timer[3], phase[3], life;
};

void updatePillarRings(void *data);
void drawPillarRings(void *data);
void renderPillarRings(PillarRings *effect);

struct Stage26Spray : Task {
    ModelLighting *model;
    Vec4 feet[2], position[20], velocity[20];
    float size[20];
    short tile[20];
    unsigned char alpha[20];
    short timer[20], phase[20], life, cut;
};

struct Stage26Fall : Task {
    ModelLighting *model;
    Vec4 position[32], velocity[32];
    float size[32];
    short tile[32];
    unsigned char alpha[32];
    short timer[32], phase[32], cut;
};

Task *startStage26Spray(ModelLighting *model, int cut);
void updateStage26Spray(void *data);
void drawStage26Spray(void *data);
void renderStage26Spray(Stage26Spray *effect);
Task *startStage26Fall(ModelLighting *model, int cut);
void updateStage26Fall(void *data);
void drawStage26Fall(void *data);
void renderStage26Fall(Stage26Fall *effect);

struct FootEmitter : Task {
    ModelLighting *model;
    Vec4 feet[2];
    short delay[2];
};

Task *attachWaterfallSpray(ModelLighting *model);
void updateFootEmitter(void *data);
void createStage26FootSplash(const Vec4 *position);

struct Stage26FootSplash : Task {
    Vec4 position, velocity;
    unsigned char life;
    Vec4 surface;
    float drift;
    unsigned char ringLife;
};

void updateStage26FootSplash(void *data);
void drawStage26FootSplash(void *data);
void renderStage26FootSplash(Stage26FootSplash *effect, int screen);

struct RiverFlash : Task {
    int frame;
};

void createStage26RiverFlash();
void updateStage26RiverFlash(void *data);
void drawStage26RiverFlash(void *data);
void renderStage26RiverFlash(RiverFlash *effect, int screen);
