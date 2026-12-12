#include "area_loading.h"
#include "linkage.h"
#include "model_frame.h"
#include "pause.h"
#include "stage.h"
#include "stage_maps.h"

extern void *graphicsDevice;

DATA_SECTION AreaSlot areaSlots[8] = {};
DATA_SECTION AreaBinding areaBindingBuffers[8][32] = {};
DATA_SECTION StageMesh *areaDrawMeshes[8] = {};
StageDrawNode areaDrawNodes[8];
DATA_SECTION unsigned short areaDrawModes[8] = {};
DATA_SECTION signed char areaLoadActive = 0;
DATA_SECTION unsigned char areaLoadStep = 0;
DATA_SECTION signed char pendingArea = 0;
DATA_SECTION AreaGeometry *pendingGeometry = 0;
DATA_SECTION signed char bindingIndex = 0;
DATA_SECTION int bindingCount = 0;
DATA_SECTION unsigned char bindingSlot = 0;
DATA_SECTION unsigned char bindingMesh = 0;
DATA_SECTION unsigned short bindingMode = 0;
DATA_SECTION int areaReadIndex = 0;

void finishAreaLoad()
{
    if (!loadAreaGeometry())
        return;
    areaLoadActive = 0;
    areaLoadStep = 0;
    pendingArea = -1;
}

// Each SMP header begins with a count, then associates one or more
// draw slots with the newly opened mesh. The bonus stages skip IO
// and use the bindings already in the slot buffer.
#define BINDINGS areaSlots[pendingGeometry->slot].bindings
int loadAreaGeometry()
{
    switch (areaLoadStep) {
    case 0:
        if (loadedAreas[pendingGeometry->slot] == pendingGeometry->mesh) {
            loadedAreas[pendingGeometry->slot] |= AreaReady;
            areaLoadStep = 6;
            return 0;
        }
        areaMeshes[pendingGeometry->slot].close();
        ++areaLoadStep;
    case 1:
        if (areaMeshes[pendingGeometry->slot].open(graphicsDevice, areaMeshNames[currentStage][pendingGeometry->mesh]))
            ++areaLoadStep;
        else
            return 0;
    case 2:
        loadedAreas[pendingGeometry->slot] = EmptyArea;
        bindingIndex = 0;
        ++areaLoadStep;
        break;
    case 3:
        if (currentStage != 29 && currentStage != 30) {
            areaReadIndex = submitAreaRead(stageMapPaths[currentStage], pendingGeometry->offset, 256, BINDINGS);
            if (areaReadIndex != -1)
                ++areaLoadStep;
        } else {
            ++areaLoadStep;
        }
        break;
    case 4:
        if (currentStage != 29 && currentStage != 30) {
            if (!pollAreaRead(areaReadIndex))
                return 0;
        }
        bindingCount = BINDINGS[0].value;
        ++areaLoadStep;
    case 5:
        ++bindingIndex;
        bindingSlot = BINDINGS[bindingIndex].slot;
        bindingMesh = BINDINGS[bindingIndex].mesh;
        bindingMode = BINDINGS[bindingIndex].mode;
        areaDrawMeshes[bindingSlot] = &areaMeshes[pendingGeometry->slot];
        if (bindingMode != 2)
            initStageDraw(&areaDrawNodes[bindingSlot], areaDrawMeshes[bindingSlot], 0);
        else
            initStageDraw(&areaDrawNodes[bindingSlot], areaDrawMeshes[bindingSlot], 1);
        areaDrawModes[bindingSlot] = bindingMode;
        bindingMesh |= AreaReady;
        loadedAreas[bindingSlot] = bindingMesh;
        if (bindingIndex < bindingCount) {
            areaLoadStep = 5;
            break;
        }
        ++areaLoadStep;
    default:
        areaLoadActive = 0;
        areaLoadStep = 0;
        pendingArea = -1;
        requestCheckpoint();
        return 1;
    }
    return 0;
}
#undef BINDINGS
