#include "linkage.h"
#include "stage.h"
#include "stage_rain.h"
#include "stage_resources.h"
#include "view.h"

DATA_SECTION signed char stopStageRain = 0;

StageRain *startStageRain()
{
    StageRain *rains = (StageRain *)createTask(updateStageRain, 23000, sizeof(StageRain), "Rains");
    int drop;
    if (rains) {
        rains->alternate = drawStageRain;
        rains->group = 17;
        for (drop = 0; drop < 32; ++drop)
            rains->streaks.state[drop] = 0;
        for (drop = 0; drop < 16; ++drop)
            rains->mist.state[drop] = 0;
        rains->leaves.state = 0;
    }
    stopStageRain = 0;
    return rains;
}

void endStageRain()
{
    stopStageRain = 1;
}

void updateStageRain(void *task)
{
    StageRain *rains = (StageRain *)task;
    Vec4 ahead;
    if ((stageSignals & EndStage) || stopStageRain) {
        destroyTask((Task *)task);
        return;
    }
    subtractVector(&ahead, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&ahead, &ahead);
    scaleXYZ(&ahead, &ahead, 200.0f);
    addVector(&rains->center, &primaryCamera->eye, &ahead);
    if (stageLayout == 2 && (missionFlags & 1) && stageEventIndex == 4)
        return;
    updateRainStreaks(rains, &rains->streaks);
    updateRainMist(rains, &rains->mist);
    updateRainLeaves(rains, &rains->leaves);
    updateRainRings(rains, &rains->rings);
    updateRainSpray(rains, &rains->spray);
}

void drawStageRain(void *task)
{
    StageRain *rains = (StageRain *)task;
    if (stageLayout == 2 && (missionFlags & 1) && stageEventIndex == 4)
        return;
    drawRainStreaks(rains, &rains->streaks);
    drawRainMist(rains, &rains->mist);
    drawRainLeaves(rains, &rains->leaves);
    drawRainRings(rains, &rains->rings, 0);
    drawRainSpray(rains, &rains->spray, 0);
}
