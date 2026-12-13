#include "block_pool.h"
#include "stage_splash.h"
#include "view.h"

#define ALLOCATE_SPLASH(pool, count) \
    resourcePool.allocate((void **)&pool, sizeof(SplashPool) * count); \
    initSplashPools(count, pool)

// Each group uses its first emitter for the area query.
#define VISIT_SPLASH(action, pool, sites) \
    if (areaIsActive(&sites[0].position, 0)) \
        action(sizeof(sites) / sizeof(SplashSite), pool, sites, splashStyles)

#define VISIT_STAGE0(action) \
    VISIT_SPLASH(action, current->pools[0], stage0SplashA); \
    VISIT_SPLASH(action, current->pools[1], stage0SplashB); \
    VISIT_SPLASH(action, current->pools[2], stage0SplashC); \
    VISIT_SPLASH(action, current->pools[3], stage0SplashD); \
    VISIT_SPLASH(action, current->pools[4], stage0SplashE)

void createStage0Splash()
{
    Stage0Splash *current = (Stage0Splash *)createTask(updateStage0Splash, 23000, sizeof(Stage0Splash), "WaterSplash00");
    current->alternate = drawStage0Splash;
    current->group = 17;
    ALLOCATE_SPLASH(current->pools[0], 4);
    ALLOCATE_SPLASH(current->pools[1], 2);
    ALLOCATE_SPLASH(current->pools[2], 4);
    ALLOCATE_SPLASH(current->pools[3], 12);
    ALLOCATE_SPLASH(current->pools[4], 12);
}

void updateStage0Splash(void *data)
{
    Stage0Splash *current = (Stage0Splash *)data;
    VISIT_STAGE0(updateSplashPools);
    drawStage0Splash(data);
}

void drawStage0Splash(void *data)
{
    Stage0Splash *current = (Stage0Splash *)data;
    if (stageSignals & EndStage) {
        resourcePool.release((void **)&current->pools[0]);
        resourcePool.release((void **)&current->pools[1]);
        resourcePool.release((void **)&current->pools[2]);
        resourcePool.release((void **)&current->pools[3]);
        resourcePool.release((void **)&current->pools[4]);
        destroyTask(current);
        return;
    }
    VISIT_STAGE0(drawSplashPools);
}

void createStage1Splash()
{
    StageSplash *current = (StageSplash *)createTask(updateStage1Splash, 23000, sizeof(StageSplash), "WaterSplash01");
    current->alternate = drawStage1Splash;
    current->group = 17;
    ALLOCATE_SPLASH(current->pool, 8);
}

void updateStage1Splash(void *data)
{
    StageSplash *current = (StageSplash *)data;
    VISIT_SPLASH(updateSplashPools, current->pool, stage1Splashes);
    drawStage1Splash(data);
}

void drawStage1Splash(void *data)
{
    StageSplash *current = (StageSplash *)data;
    if (stageSignals & EndStage) {
        resourcePool.release((void **)&current->pool);
        destroyTask(current);
        return;
    }
    VISIT_SPLASH(drawSplashPools, current->pool, stage1Splashes);
}

void createStage3Splash()
{
    StageSplash *current = (StageSplash *)createTask(updateStage3Splash, 23000, sizeof(StageSplash), "WaterSplash03");
    current->alternate = drawStage3Splash;
    current->group = 17;
    ALLOCATE_SPLASH(current->pool, 12);
}

void updateStage3Splash(void *data)
{
    StageSplash *current = (StageSplash *)data;
    VISIT_SPLASH(updateSplashPools, current->pool, stage3Splashes);
    drawStage3Splash(data);
}

void drawStage3Splash(void *data)
{
    StageSplash *current = (StageSplash *)data;
    if (stageSignals & EndStage) {
        resourcePool.release((void **)&current->pool);
        destroyTask(current);
        return;
    }
    VISIT_SPLASH(drawSplashPools, current->pool, stage3Splashes);
}

void createStage4Splash()
{
    Stage4Splash *current = (Stage4Splash *)createTask(updateStage4Splash, 23000, sizeof(Stage4Splash), "WaterSplash04");
    current->alternate = drawStage4Splash;
    current->group = 17;
    ALLOCATE_SPLASH(current->pool, 10);
    ALLOCATE_SPLASH(current->stream, 12);
    initSplashBursts(current);
}

#define IN_POOL_AREA() \
    (primaryCamera->eye.x > 2701 && primaryCamera->eye.x < 10314 && \
     primaryCamera->eye.z > -7258 && primaryCamera->eye.z < 5000)

void updateStage4Splash(void *data)
{
    Stage4Splash *current = (Stage4Splash *)data;
    if (IN_POOL_AREA()) {
        updateSplashPools(10, current->pool, stage4Pool, splashStyles);
        updateSplashBursts(current);
    }
    VISIT_SPLASH(updateSplashPools, current->stream, stage4Stream);
    drawStage4Splash(data);
}

void drawStage4Splash(void *data)
{
    Stage4Splash *current = (Stage4Splash *)data;
    if (stageSignals & EndStage) {
        resourcePool.release((void **)&current->pool);
        resourcePool.release((void **)&current->stream);
        destroyTask(current);
        return;
    }
    if (IN_POOL_AREA()) {
        drawSplashPools(10, current->pool, stage4Pool, splashStyles);
        drawSplashBursts(current);
    }
    VISIT_SPLASH(drawSplashPools, current->stream, stage4Stream);
}
