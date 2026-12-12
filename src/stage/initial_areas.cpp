#include "area_loading.h"
#include "linkage.h"
#include "model_frame.h"
#include "stage.h"
#include "stage_resources.h"

extern const char *areaDirectories[31];

DATA_SECTION int stageLoadStep = 0;
DATA_SECTION signed char stageSlotIndex = 0;
DATA_SECTION short geometryIndex = 0;
DATA_SECTION AreaGeometry *initialGeometry = 0;
DATA_SECTION unsigned char areaLayout = 0;

void setAreaMeshNames()
{
    int i;
    for (i = 0; i < 8; ++i)
        areaMeshes[i].setName(areaDirectories[currentStage]);
}

#define LAYOUT stageAreaLayouts[currentStage][areaLayout]
int loadInitialAreas()
{
    switch (stageLoadStep) {
    case 200:
        resetAreaReads();
        if (stageLayout < 3)
            areaLayout = (unsigned char)stageLayout;
        else
            areaLayout = 0;
        for (stageSlotIndex = 0; stageSlotIndex < (signed char)LAYOUT.count; ++stageSlotIndex) {
            areaSlots[stageSlotIndex].flags = LAYOUT.slots[stageSlotIndex].flags;
            // VC7.1 advances its register choice here without emitting a test.
            if (stageSlotIndex) {}
            loadedAreas[stageSlotIndex] = EmptyArea;
        }
        stageSlotIndex = 0;
        ++stageLoadStep;
    case 201:
        geometryIndex = (short)(LAYOUT.first + stageSlotIndex);
        initialGeometry = &LAYOUT.geometry[geometryIndex];
        if (areaSlots[stageSlotIndex].flags & 0x10) {
            areaDrawModes[initialGeometry->slot] = 0;
            stageLoadStep = 204;
            break;
        }
        pendingGeometry = initialGeometry;
        areaLoadStep = 0;
        ++stageLoadStep;
    case 202:
        if (!loadAreaGeometry())
            break;
        stageLoadStep += 2;
    case 204:
        ++stageSlotIndex;
        if (stageSlotIndex < LAYOUT.count) {
            stageLoadStep = 201;
            break;
        }
        ++stageLoadStep;
        break;
    // Only stage 4 lists an extra block. The steps still run but
    // do not issue another read in this build.
    case 205:
        if (!extraAreaBlocks[currentStage].count)
            return 1;
        stageSlotIndex = 0;
        ++stageLoadStep;
    case 206:
        ++stageLoadStep;
    case 207:
        ++stageLoadStep;
        break;
    case 208:
        ++stageLoadStep;
        break;
    case 209:
        ++stageSlotIndex;
        if (stageSlotIndex >= extraAreaBlocks[currentStage].count)
            return 1;
        stageLoadStep = 206;
        break;
    }
    return 0;
}
#undef LAYOUT
