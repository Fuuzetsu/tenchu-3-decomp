#include "camera_data.h"
#include "block_pool.h"
#include "resource.h"
#include "linkage.h"
#include "screen.h"
#include "stage.h"
#include "results.h"

#define CAMERA_ARCHIVE "\\BIN\\CAM.BIN;1"

// The executable seeks one byte before the archive's stage 17 entry.
DATA_SECTION int eventCameraOffsets[] = {
    30640, 30896, 31792, 32688, 33104, 33440, 34336, 35232, 38176, 39072,
    -1, -1, -1, -1, -1, -1, 30640, 39967, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, 30640, -1, -1,
};
DATA_SECTION int shotOffsets[] = {0, 6816, 13520, 19744};

enum CameraLoadStep {
    AllocateEvents, ReadEvents, WaitEvents,
    AllocateShared, ReadShared, WaitShared,
    AllocateFirst, ReadFirst, WaitFirst,
    AllocateSecond, ReadSecond, WaitSecond
};

int loadCameraData()
{
    switch (resourceLoadStep) {
    case AllocateEvents:
        if (eventCameraOffsets[currentStage] > -1) {
            resourcePool.allocate(&eventCameraBank.buffer, 0x1800);
            resourceReady = 0;
            prepareResource(0);
            ++resourceLoadStep;
        } else {
            resourceReady = 1;
            resourceLoadStep += 2;
        }
        break;
    case ReadEvents:
        if (readResource(CAMERA_ARCHIVE, eventCameraBank.buffer, eventCameraOffsets[currentStage],
                         0x1800, &resourceReady) <= 0)
            return 0;
        ++resourceLoadStep;
        // fall through
    case WaitEvents:
        if (!resourceReady)
            return 0;
        parseEventCameras();
        ++resourceLoadStep;
        break;

    case AllocateShared:
        resourcePool.allocate(&shotBanks[2].buffer, 0x3000);
        resourceReady = 0;
        prepareResource(0);
        ++resourceLoadStep;
        break;
    case ReadShared:
        if (readResource(CAMERA_ARCHIVE, shotBanks[2].buffer, shotOffsets[3],
                         0x3000, &resourceReady) <= 0)
            return 0;
        ++resourceLoadStep;
        // fall through
    case WaitShared:
        if (!resourceReady)
            return 0;
        ++resourceLoadStep;
        break;

    case AllocateFirst:
        resourcePool.allocate(&shotBanks[0].buffer, 0x2000);
        resourceReady = 0;
        prepareResource(0);
        ++resourceLoadStep;
        break;
    case ReadFirst:
        if (readResource(CAMERA_ARCHIVE, shotBanks[0].buffer,
                         shotOffsets[missionStats[0].character < 3 ? missionStats[0].character : 0],
                         0x2000, &resourceReady) <= 0)
            return 0;
        ++resourceLoadStep;
        // fall through
    case WaitFirst:
        if (!resourceReady)
            return 0;
        if (gameFlags & SplitScreen)
            ++resourceLoadStep;
        else
            resourceLoadStep = WaitSecond;
        break;

    case AllocateSecond:
        resourcePool.allocate(&shotBanks[1].buffer, 0x2000);
        resourceReady = 0;
        prepareResource(0);
        ++resourceLoadStep;
        break;
    case ReadSecond:
        if (readResource(CAMERA_ARCHIVE, shotBanks[1].buffer,
                         shotOffsets[missionStats[1].character < 3 ? missionStats[1].character : 0],
                         0x2000, &resourceReady) <= 0)
            return 0;
        ++resourceLoadStep;
        // fall through
    case WaitSecond:
        if (!resourceReady)
            return 0;
        parseShotBanks();
        return 1;
    }
    return 0;
}
