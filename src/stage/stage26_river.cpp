#include "lens_flare.h"
#include "river_task.h"
#include "stage26_river.h"

void createStage26FallWater()
{
    FallWater *current = (FallWater *)createTask(updateFallWater, 23000, sizeof(FallWater), "St26FallWater");
    current->alternate = drawFallWater;
    current->group = 17;
    current->cut = eventCut;
    current->unused22 = 0;
    current->scroll = 0;
    current->fastScroll = 0;
    current->intensity = 128;
    current->descending = 0;
    current->delay = 0;
    initFallWater(current);
}

void updateFallWater(void *data)
{
    FallWater *current = (FallWater *)data;
#define RIVER_SPEED 0.0012f
    enum { high = 127, low = 81 };
#include "river_scroll.inl"
    drawFallWater(data);
}

void drawFallWater(void *data)
{
    FallWater *current = (FallWater *)data;
    if ((stageSignals & EndStage) || current->cut != eventCut) {
        destroyTask(current);
        return;
    }
    if (!(gameFlags & SplitScreen))
        renderFallWater(current, 0);
    else {
        renderFallWater(current, 1);
        renderFallWater(current, 2);
    }
}

void createStage26River()
{
    Stage26River *current;
    Vec4 splashes[8];
    int i;
    createFallSmoke();
    current = (Stage26River *)createTask(updateStage26River, 23000, sizeof(Stage26River), "St26River");
    current->alternate = drawStage26River;
    current->group = 17;
    current->scroll = 0;
    current->fastScroll = 0;
    current->intensity = 89;
    current->descending = 0;
    current->delay = 0;
    initStage26River(current);
    createRiverLip();
    createRiverEdge();

    splashes[0].x = 8600;
    splashes[0].y = -70;
    splashes[0].z = -10050;
    splashes[0].w = 1;
    splashes[1].x = 8529;
    splashes[1].y = -70;
    splashes[1].z = -10140;
    splashes[1].w = 1;
    splashes[2].x = 8555;
    splashes[2].y = -70;
    splashes[2].z = -10452;
    splashes[2].w = 1;
    splashes[3].x = 8612;
    splashes[3].y = -70;
    splashes[3].z = -9810;
    splashes[3].w = 1;
    splashes[4].x = 8672;
    splashes[4].y = -70;
    splashes[4].z = -8371;
    splashes[4].w = 1;
    splashes[5].x = 8495;
    splashes[5].y = -70;
    splashes[5].z = -7680;
    splashes[5].w = 1;
    splashes[6].x = 8421;
    splashes[6].y = -70;
    splashes[6].z = -7581;
    splashes[6].w = 1;
    splashes[7].x = 8532;
    splashes[7].y = -70;
    splashes[7].z = -7566;
    splashes[7].w = 1;
    for (i = 0; i < 8; ++i)
        createRiverSplash(&splashes[i]);
    createStage26Flare();
}

void updateStage26River(void *data)
{
    Stage26River *current = (Stage26River *)data;
#define RIVER_SPEED 0.0128f
    enum { high = 89, low = 65 };
#include "river_scroll.inl"
    drawStage26River(data);
}

RIVER_DRAW(Stage26River)

void createRiverEdge()
{
    RiverEdge *current = (RiverEdge *)createTask(updateRiverEdge, 23000, sizeof(RiverEdge), "St26River2");
    current->alternate = drawRiverEdge;
    current->group = 17;
    current->scroll = 0;
    current->fastScroll = 0;
    current->intensity = 89;
    current->descending = 0;
    current->delay = 0;
    initRiverEdge(current);
}

void updateRiverEdge(void *data)
{
    RiverEdge *current = (RiverEdge *)data;
#define RIVER_SPEED 0.0128f
    enum { high = 89, low = 65 };
#include "river_scroll.inl"
    drawRiverEdge(data);
}

RIVER_DRAW(RiverEdge)

void createRiverLip()
{
    RiverLip *current = (RiverLip *)createTask(updateRiverLip, 23000, sizeof(RiverLip), "St26FallRiver");
    current->alternate = drawRiverLip;
    current->group = 17;
    current->scroll = 0;
    initRiverLip(current);
}

void updateRiverLip(void *data)
{
    RiverLip *current = (RiverLip *)data;
    current->scroll += 0.0128f;
    if (current->scroll > 1)
        current->scroll -= 1;
    drawRiverLip(data);
}

RIVER_DRAW(RiverLip)
