#include "enemy.h"
#include "stage_control.h"
#include "stage_maps.h"
#include "stage_moon.h"
#include "view.h"

#define SINGLE_AREA(draw) \
    stageBoxQuery = 0; \
    stageFallZone = 0; \
    selectEnemyLayer = 0; \
    findHeightMap = firstHeightMap; \
    stageActorResponse = 0; \
    stageZoneCheck = 0; \
    updateStageArea = draw

int startSingleArea()
{
    SINGLE_AREA(drawSingleArea);
    return 1;
}

int startStage12()
{
    SINGLE_AREA(drawStage12);
    return 1;
}

int startStage13()
{
    SINGLE_AREA(drawSingleArea);
    Moon *moon = (Moon *)createTask(updateStage13Moon, 23000, sizeof(Moon), "MOON1");
    if (moon) {
        moonActive = 1;
        moon->phase = 0;
        moon->radius = 400.0f;
        moon->view = &primaryView;
        moon->camera = primaryCamera;
        moon->enabled = 1;
        moon->group = 17;
    }
    return 1;
}
