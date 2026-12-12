#include "area_loading.h"
#include "stage.h"
#include "stage_resources.h"

// A single mesh may supply several draw slots. Invalidate dependent
// slots before a new request replaces their backing geometry.
void changeStage0Area(signed char area)
{
    if (!area) {
        loadedAreas[1] = EmptyArea;
        loadedAreas[2] = EmptyArea;
        loadedAreas[3] = EmptyArea;
        loadedAreas[4] = EmptyArea;
        loadedAreas[5] = EmptyArea;
    }
}

void changeStage1Area(signed char area)
{
    switch (areaGeometry[area].slot) {
    case 2:
        loadedAreas[6] = EmptyArea;
    }
}

void changeStage2Area(signed char area)
{
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[7] = EmptyArea;
        break;
    case 1:
        loadedAreas[6] = EmptyArea;
        break;
    case 2:
        loadedAreas[5] = EmptyArea;
        loadedAreas[4] = EmptyArea;
    }
}

void changeStage3Area(signed char area)
{
    if (mission->player->position.x < 10500.0f) {
        switch (areaGeometry[area].slot) {
        case 1:
            loadedAreas[3] = EmptyArea;
            loadedAreas[5] = EmptyArea;
            break;
        case 2:
            loadedAreas[4] = EmptyArea;
        }
    }
}

void changeStage4Area(signed char area)
{
    if (!area)
        loadedAreas[3] = EmptyArea;
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[4] = EmptyArea;
        break;
    case 1:
        loadedAreas[5] = EmptyArea;
        loadedAreas[6] = EmptyArea;
        break;
    case 2:
        loadedAreas[7] = EmptyArea;
    }
}

void changeStage5Area(signed char area)
{
    if (area == 10)
        loadedAreas[1] = EmptyArea;
    else if (stageLayout && area == 8)
        loadedAreas[0] = EmptyArea;
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[4] = EmptyArea;
        break;
    case 1:
        loadedAreas[5] = EmptyArea;
    }
}

void changeStage6Area(signed char area)
{
    if (area == 8)
        loadedAreas[1] = EmptyArea;
    else if (area == 6 && (loadedAreas[0] & ~AreaReady) == 8)
        loadedAreas[0] = EmptyArea;
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[6] = EmptyArea;
        break;
    case 2:
        loadedAreas[7] = EmptyArea;
    }
}

void changeStage7Area(signed char area)
{
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[4] = EmptyArea;
        break;
    case 2:
        loadedAreas[5] = EmptyArea;
        break;
    case 3:
        loadedAreas[6] = EmptyArea;
    }
}

void changeStage8Area(signed char area)
{
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[3] = EmptyArea;
        break;
    case 1:
        loadedAreas[4] = EmptyArea;
    }
}

void changeStage9Area(signed char area)
{
    switch (areaGeometry[area].slot) {
    case 0:
        loadedAreas[3] = EmptyArea;
        loadedAreas[4] = EmptyArea;
        break;
    case 1:
        loadedAreas[5] = EmptyArea;
        loadedAreas[6] = EmptyArea;
    }
}

extern AreaDestination stage1Destinations[];
extern AreaDestination stage2Destinations[];
extern AreaDestination stage3Destinations[];
extern AreaDestination stage4Destinations[];
extern AreaDestination stage5Destinations[];
extern AreaDestination stage6Destinations[];
extern AreaDestination stage7Destinations[];
extern AreaDestination stage8Destinations[];
extern AreaDestination stage9Destinations[];

void initAreaLoading()
{
    int slot;
    areaLoadStep = 0;
    pendingArea = -1;
    areaLoadActive = 0;
    bindingIndex = 0;
    areaDestinations = 0;
    for (slot = 0; slot < 8; ++slot)
        loadedAreas[slot] = EmptyArea;
    if (currentStage <= 9 || currentStage >= 29) {
        lastArea = areaRanges[currentStage].last;
        firstArea = areaRanges[currentStage].first;
        areaGeometry = stageAreaLayouts[currentStage][stageLayout].geometry;
    }
    switch (currentStage) {
    case 0:
        onAreaChange = changeStage0Area;
        break;
    case 1:
        onAreaChange = changeStage1Area;
        areaDestinations = stage1Destinations;
        break;
    case 2:
        onAreaChange = changeStage2Area;
        areaDestinations = stage2Destinations;
        break;
    case 3:
        onAreaChange = changeStage3Area;
        areaDestinations = stage3Destinations;
        break;
    case 4:
        onAreaChange = changeStage4Area;
        areaDestinations = stage4Destinations;
        break;
    case 5:
        onAreaChange = changeStage5Area;
        areaDestinations = stage5Destinations;
        break;
    case 6:
        onAreaChange = changeStage6Area;
        areaDestinations = stage6Destinations;
        break;
    case 7:
        onAreaChange = changeStage7Area;
        areaDestinations = stage7Destinations;
        break;
    case 8:
        onAreaChange = changeStage8Area;
        areaDestinations = stage8Destinations;
        break;
    case 9:
        onAreaChange = changeStage9Area;
        areaDestinations = stage9Destinations;
        break;
    default:
        onAreaChange = 0;
    }
    resetAreaQueue();
}
