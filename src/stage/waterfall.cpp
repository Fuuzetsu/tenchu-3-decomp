#include "linkage.h"
#include "waterfall.h"

DATA_SECTION Task *stage26Waterfall = 0;

Task *createStage26Waterfall()
{
    Waterfall *current = (Waterfall *)createTask(updateWaterfall, 23010, sizeof(Waterfall), "Fal26");
    int i;
    Vec4 drift;
    if (current) {
        current->alternate = drawWaterfall;
        current->group = 17;
        current->left.x = 7251.6f;
        current->left.y = -44.1f;
        current->left.z = -8344.7f;
        current->left.w = 1;
        current->right.x = 7751.6f;
        current->right.y = -44.1f;
        current->right.z = -8344.7f;
        current->right.w = 1;
        current->pool.x = 7501.6f;
        current->pool.y = 14083.3f;
        current->pool.z = -5892.9f;
        current->pool.w = 1;
        current->velocity.x = 0;
        current->velocity.y = 0;
        current->velocity.z = 6;
        current->velocity.w = 0;
        current->drop = 14127.3f;
        current->ending = 0;
        for (i = 0; i < 200; ++i)
            current->mist.phase[i] = 0;
        for (i = 0; i < 600; ++i) {
            current->haze.angle[i] = 0;
            current->haze.spin[i] = 0;
            current->haze.phase[i] = 0;
        }
        for (i = 0; i < 100; ++i)
            current->foam.phase[i] = 0;
        createFallStream();
        for (i = 0; i < 4; ++i) {
            drift.x = (randomUnit() + -0.5f) * 100;
            drift.y = -10;
            drift.z = (randomUnit() + -0.5f) * 100;
            drift.w = 0;
            addVector(&drift, &drift, &current->pool);
            createFallRings(&drift);
            createFallRipples(&drift);
        }
    }
    stage26Waterfall = current;
    return stage26Waterfall;
}

void updateWaterfall(void *data)
{
    Waterfall *current = (Waterfall *)data;
    if (stageSignals & EndStage) {
        if (current->ending) {
            stage26Waterfall = 0;
            destroyTask((Task *)data);
            return;
        }
        current->ending = 1;
    }
    updateWaterfallMist(current, &current->mist);
    updateWaterfallHaze(current, &current->haze);
    updateWaterfallFoam(current, &current->foam);
}

void drawWaterfall(void *data)
{
    Waterfall *current = (Waterfall *)data;
    drawWaterfallMist(current, &current->mist);
    drawWaterfallHaze(current, &current->haze);
    drawWaterfallFoam(current, &current->foam);
}
