#pragma once

#include "stage.h"

struct SplashStyle {
    float radius, growth;
    unsigned char scatter, unused09, speed, variation;
    unsigned color;
    unsigned char unused10, slots, interval, lifetime;
};

struct SplashSite {
    Vec4 position;
    unsigned char direction, style;
};

struct SplashPool {
    Vec4 position[8], velocity[8];
    unsigned char life[8], tile[8], delay;
};

struct Stage0Splash : Task {
    SplashPool *pools[5];
};

struct StageSplash : Task {
    SplashPool *pool;
};

struct SplashBurst {
    float size[8];
    Vec4 position[8], velocity[8];
    unsigned char tile[8];
    signed char surfaceLife[8];
    float level;
    unsigned char life;
};

struct Stage4Splash : Task {
    SplashPool *pool, *stream;
    SplashBurst bursts[3];
};

extern SplashStyle splashStyles[12];
extern SplashSite stage0SplashA[4], stage0SplashB[2], stage0SplashC[4];
extern SplashSite stage0SplashD[12], stage0SplashE[12];
extern SplashSite stage1Splashes[8], stage3Splashes[12];
extern SplashSite stage4Pool[10], stage4Stream[12];
extern Vec4 stage4BurstPositions[12];

void initSplashPools(int count, SplashPool *pools);
void updateSplashPools(int count, SplashPool *pools, SplashSite *sites, SplashStyle *styles);
void drawSplashPools(int count, SplashPool *pools, SplashSite *sites, SplashStyle *styles);
void renderSplashPools(int screen, int count, SplashPool *pools, SplashSite *sites, SplashStyle *styles);

void createStage0Splash();
void updateStage0Splash(void *data);
void drawStage0Splash(void *data);
void createStage1Splash();
void updateStage1Splash(void *data);
void drawStage1Splash(void *data);
void createStage3Splash();
void updateStage3Splash(void *data);
void drawStage3Splash(void *data);
void createStage4Splash();
void updateStage4Splash(void *data);
void drawStage4Splash(void *data);
void initSplashBursts(void *data);
void updateSplashBursts(void *data);
void drawSplashBursts(void *data);
void renderSplashBursts(void *data);
