#include "model.h"
#include "linkage.h"

extern "C" void *memcpy(void *out, const void *source, unsigned size);

DATA_SECTION ModelResource modelResources[ModelResourceCount] = {};
DATA_SECTION int modelView = 0;
DATA_SECTION int modelResetState = 0;

void resetModelResources()
{
    int i, j;
    modelResetState = 0;
    for (i = 0; i < ModelResourceCount; ++i) {
        modelResources[i].model = 0;
        modelResources[i].lighting = 0;
        modelResources[i].animations = 0;
        modelResources[i].flags = 0;
        modelResources[i].unknown30 = -1;
        for (j = 0; j < 4; ++j)
            modelResources[i].parts[j] = -1;
        for (j = 0; j < 2; ++j)
            modelResources[i].detailParts[j] = -1;
        modelResources[i].unknown28 = -1;
        modelResources[i].unknown2c = -1;
        for (j = 0; j < 9; ++j) {
            modelResources[i].unknown5c[j] = -1;
            modelResources[i].unknown38[j] = -1;
            modelResources[i].unknowna4[j] = -1;
            modelResources[i].unknown80[j] = -1;
        }
        for (j = 0; j < 2; ++j) {
            modelResources[i].unknownd0[j] = -1;
            modelResources[i].unknownc8[j] = -1;
        }
        for (j = 0; j < 7; ++j) {
            modelResources[i].unknownf4[j] = -1;
            modelResources[i].unknownd8[j] = -1;
        }
    }
}

unsigned char *animationBank(int id)
{
    unsigned char *bank = modelResources[id].animations;
    return bank;
}

Model *getModel(unsigned id)
{
    Model *model = 0;
    if (id > ModelResourceCount - 1)
        return 0;
    if (modelResources[id].flags & ModelUnavailable)
        return 0;
    if (!(modelResources[id].flags & ModelReady))
        return 0;
    model = modelResources[id].model;
    return model;
}

int modelReady(int id)
{
    if (modelResources[id].flags & ModelUnavailable)
        return 0;
    if (!(modelResources[id].flags & ModelReady))
        return 0;
    return 1;
}

void swapModelResources(int first, int second)
{
    if (!(modelResources[first].flags & ModelReady))
        return;
    if (!(modelResources[second].flags & ModelReady))
        return;
    ModelResource *firstSlot = &modelResources[first];
    ModelResource *modelB = &modelResources[second];
    ModelResource tempSlot;

    // Retail passes 17 bytes, including just the first byte of parts[0].
    memcpy(&tempSlot, firstSlot, 17);
    memcpy(firstSlot, modelB, 17);
    memcpy(modelB, &tempSlot, 17);

    // Keep each slot's original animation bank and high flag pair.
    unsigned slotAFlags = modelResources[second].flags & 0x180000;
    unsigned bFlags = modelResources[first].flags & 0x180000;
    unsigned char *firstAnimations = modelResources[second].animations;
    unsigned char *bBank = modelResources[first].animations;
    modelResources[first].animations = firstAnimations;
    modelResources[second].animations = bBank;
    modelResources[first].flags &= ~0x180000;
    modelResources[first].flags |= slotAFlags;
    modelResources[second].flags &= ~0x180000;
    modelResources[second].flags |= bFlags;
}

int releaseModelResource(int id)
{
    if (modelResources[id].model) {
        Model *resource = modelResources[id].model;
        resource->close();
        resource->closeMotion();
        releaseModel(resource);
    }
    modelResources[id].flags = 0;
    modelResources[id].model = 0;
    modelResources[id].lighting = 0;
    modelResources[id].animations = 0;
    return 1;
}
