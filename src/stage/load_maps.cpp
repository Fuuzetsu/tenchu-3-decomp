#include "block_pool.h"
#include "linkage.h"
#include "resource.h"
#include "screen.h"
#include "stage.h"
#include "stage_maps.h"
#include "stage_props.h"

DATA_SECTION signed char resourceReady = 0;
DATA_SECTION signed char resourceLoadStep = 0;
DATA_SECTION signed char stageMapIndex = 0;
DATA_SECTION HeightMap *heightMaps[8] = {};
DATA_SECTION float heightMapSpacing = 0.0f;
DATA_SECTION HeightBlock *selectedHeightBlocks = 0;
DATA_SECTION unsigned char heightLayout = 0;

// The height buffers have explicit capacities. The area file reader
// allocates its buffers on demand. Both paths wait for completion
// after the request is accepted.
int loadStageMaps()
{
    switch (resourceLoadStep) {
    case 0:
        resourceReady = 0;
        stageMapIndex = 0;
        ++resourceLoadStep;
    case 1:
        ++resourceLoadStep;
    case 2:
        if (gameFlags & SplitScreen)
            heightLayout = 0;
        else
            heightLayout = (unsigned char)stageLayout;
        selectedHeightBlocks = stageHeightSets[currentStage].blocks + stageHeightSets[currentStage].first[heightLayout];
        ++resourceLoadStep;
    case 3:
        if (!selectedHeightBlocks[stageMapIndex].capacity) {
            stageMapIndex = 0;
            resourceLoadStep += 4;
            heightMapSpacing = 50.0f;
            break;
        }
        ++resourceLoadStep;
    case 4:
        resourcePool.allocate((void **)&heightMaps[stageMapIndex], selectedHeightBlocks[stageMapIndex].capacity);
        resourceReady = 0;
        ++resourceLoadStep;
        break;
    case 5:
        if (readResource(heightMapPaths[currentStage], heightMaps[stageMapIndex],
                         selectedHeightBlocks[stageMapIndex].offset, selectedHeightBlocks[stageMapIndex].bytes,
                         &resourceReady) <= 0)
            return 0;
        ++resourceLoadStep;
    case 6:
        if (!resourceReady)
            return 0;
        ++stageMapIndex;
        if (stageMapIndex < heightMapCounts[currentStage]) {
            resourceLoadStep -= 2;
            break;
        }
        heightMapSpacing = heightMaps[0]->spacing;
        stageMapIndex = 0;
        ++resourceLoadStep;
    case 7:
        if (!areaMapCounts[currentStage]) {
            resourceLoadStep = 11;
            stageMapIndex = 0;
            break;
        }
        ++resourceLoadStep;
    case 8:
        resourceReady = 0;
        ++resourceLoadStep;
    case 9:
        if (currentStage != 29 && currentStage != 30) {
            if (allocateResource(stageMapPaths[currentStage], (void **)&areaMaps[stageMapIndex],
                                 stageAreaBlocks[currentStage][stageMapIndex].offset,
                                 stageAreaBlocks[currentStage][stageMapIndex].bytes, &resourceReady, 0) <= 0)
                return 0;
        } else {
            resourceReady = 1;
        }
        ++resourceLoadStep;
        break;
    case 10:
        if (!resourceReady)
            return 0;
        ++stageMapIndex;
        if (stageMapIndex < areaMapCounts[currentStage])
            resourceLoadStep = 7;
        else
            ++resourceLoadStep;
        break;
    case 11:
        return 1;
    }
    return 0;
}
