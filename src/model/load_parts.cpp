#include "controller.h"
#include "linkage.h"
#include "model.h"
#include "model_draw.h"
#include "settings.h"
#include "stage_resources.h"

extern void *graphicsDevice;

DATA_SECTION int itemFileIndex = 0;
DATA_SECTION int equipmentFileIndex = 0;
DATA_SECTION Model *loadingModel = 0;

int loadModelSlot(StageLoad *load, int slot, int flags)
{
    return loadModelAs(load, slot, slot, flags);
}

// This entry point accepts a source ID but uses the destination for both.
int loadSelectedModel(StageLoad *load, int source, int slot, int flags)
{
    return loadModelAs(load, slot, slot, flags);
}

int loadModelAs(StageLoad *load, int source, int slot, int flags)
{
    int animationSize, model, meshBytes, modelStart;
    if (slot != source)
        model = source;
    else
        model = -1;
    if (flags & LoadLegacy) {
        modelStart = 0;
        meshBytes = 0;
        animationSize = 0;
        if (source == 94) {
            legacyEquipment[equipmentFileIndex].open(graphicsDevice, equipmentFiles[equipmentFileIndex], 2);
            if (equipmentFileIndex == 35)
                return 1;
            ++equipmentFileIndex;
        }
        if (source == 93) {
            legacyItems[itemFileIndex].open(graphicsDevice, itemFiles[itemFileIndex], 0);
            if (itemFileIndex == 70)
                return 1;
            ++itemFileIndex;
        }
        return 0;
    }
    if (flags & ExtraMesh) {
        modelStart = extraModelLocations[source].meshOffset;
        meshBytes = extraModelLocations[source].meshBytes;
        animationSize = 0;
        return loadModelParts(load, modelStart, meshBytes, model, animationSize, slot);
    }
    if (flags & ExtraMeshAndMotion) {
        modelStart = extraModelLocations[source].meshOffset;
        meshBytes = extraModelLocations[source].meshBytes;
        animationSize = extraModelLocations[source].motionBytes;
        return loadModelParts(load, modelStart, meshBytes, model, animationSize, slot);
    }
    modelStart = modelLocations[source].meshOffset;
    meshBytes = modelLocations[source].meshBytes;
    animationSize = modelLocations[source].motionBytes;
    if (!gameLanguage && modelLocations[source].alternateBytes)
        animationSize = modelLocations[source].alternateBytes;
    if (flags & OmitMesh)
        meshBytes = 0;
    if (flags & OmitMotion)
        animationSize = 0;
    return loadModelParts(load, modelStart, meshBytes, model, animationSize, slot);
}

int loadModelParts(StageLoad *load, int meshOffset, int meshBytes, int replacement, int motionBytes, int slot)
{
    int source = slot;
    if (replacement != -1)
        source = replacement;
    if (!meshBytes && !load->modelPhase)
        load->modelPhase = 1;
    // A failed read leaves the phase and the in-progress model for the next poll.
    switch (load->modelPhase) {
    case 0:
        if (modelResources[slot].model) {
            loadingModel = modelResources[slot].model;
            if (loadingModel->resourceId != source)
                releaseModelResource(slot);
            loadingModel = 0;
        }
        if (!modelResources[slot].model && modelFiles[source].mesh) {
            if (!loadingModel) {
                if (!modelResources[slot].animations)
                    loadingModel = acquireModel();
                else
                    loadingModel = (Model *)modelResources[slot].animations;
            }
            loadingModel->setTextureFolder(0, 0);
            loadingModel->setTextureFolder(modelFiles[source].alternate, 1);
            loadingModel->setTextureFolder(modelFiles[source].texture, 2);
            if (!loadingModel->open(graphicsDevice, modelFiles[source].mesh))
                return 0;
            loadingModel->slot = slot;
            loadingModel->resourceId = source;
            modelResources[slot].model = loadingModel;
            loadingModel = 0;
        }
        ++load->modelPhase;
    case 1:
        ++load->modelPhase;
    case 2:
        if (motionBytes == -1 || !motionBytes)
            goto motionComplete;
        if (!modelResources[slot].animations && modelFiles[slot].motion) {
            if (!loadingModel) {
                if (!modelResources[slot].model) {
                    loadingModel = acquireModel();
                    modelResources[slot].model = loadingModel;
                } else {
                    loadingModel = modelResources[slot].model;
                }
            }
            if (!gameLanguage && modelLocations[slot].alternateBytes && !onlineSessionActive()) {
                if (!loadingModel->loadMotion(modelFiles[slot].alternate, 0))
                    return 0;
            } else {
                if (!loadingModel->loadMotion(modelFiles[slot].motion, 0))
                    return 0;
            }
            loadingModel->slot = slot;
            loadingModel->resourceId = source;
            modelResources[slot].animations = loadingModel->animation;
            modelResources[slot].model = loadingModel;
            loadingModel = 0;
        }
motionComplete:
        ++load->modelPhase;
    case 3:
        ++load->modelPhase;
    case 4:
        modelResources[slot].flags |= 0x100000;
        modelResources[slot].flags &= ~ModelUnavailable;
        modelResources[slot].flags |= ModelReady;
        load->modelPhase = 0;
        return 1;
    }
    return 0;
}
