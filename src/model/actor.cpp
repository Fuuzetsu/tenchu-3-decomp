#include "block_pool.h"
#include "linkage.h"
#include "model_channel.h"
#include "model_motion.h"
#include "model_pool.h"
#include "screen.h"
#include "view.h"

extern void *graphicsDevice;
extern "C" void *memset(void *dest, int value, unsigned size);

// The linker shares the two no-op resource checks with the lighting hook.
int checkModelResource(void *data);
int checkModelResource(void *data, int mode);

DATA_SECTION Vec4 defaultLightScale = {128, 128, 128, 128};

int copyModelBounds(ModelLighting *model)
{
    copyVector(&model->localMin, &((Vec4 *)model->base)[1]);
    copyVector(&model->localMax, &((Vec4 *)model->base)[2]);
    return 1;
}

void resetAppearance(ModelLighting *model, void *base, void *lighting)
{
    int unused = 0;
    model->sortKey = 0;
    model->drawType = 13;
    model->next = 0;
    model->previous = (ModelDrawNode *)-1;
    model->base = base;
    model->resource = base;
    model->format = NewModel;
    model->frame = 0;
    model->flags = 0;
    model->modelId = 0x800;
    model->viewDetail[1] = 0;
    model->viewDetail[0] = 0;
    model->farLimit = 0.0f;
    model->renderFlags = 0;
    model->requestedFrame = 0;
    model->submittedFrame = 0;
    model->unknownC0 = 0;
    if (lighting) {
        int mode;
        switch (model->modelId) {
        case 32: case 35: case 36: case 39: case 69: case 70:
            mode = 3;
            break;
        default:
            mode = 1;
        }
        checkModelResource(lighting, mode);
        model->alternate = lighting;
        model->highlightData = 0;
        model->flags |= 2;
    } else {
        model->alternate = model->highlightData = 0;
    }
    // An empty conditional preserves the register choice at this call in VC7.1.
    if (model->base) {}
    copyModelBounds(model);
    model->farLimit = 10000.0f;
}

void initActorModel(ModelLighting *model, void *base, void *lighting)
{
    int unused = 1;
    model->sortKey = 0;
    model->drawType = 13;
    model->next = 0;
    model->previous = (ModelDrawNode *)-1;
    model->base = base;
    model->resource = base;
    checkModelResource(base);
    model->format = NewModel;
    model->frame = 0;
    model->flags = 0;
    model->motionFlags = NoMotion;
    model->modelId = 0;
    model->viewDetail[1] = 0;
    model->viewDetail[0] = 0;
    model->motionFrame = 0.0f;
    model->lastFrame = 0.0f;
    model->motionSpeed = 1.0f;
    model->renderFlags = 0;
    model->farLimit = 0.0f;
    model->unknown68 = 0.0f;
    model->unknown6c = 0.0f;
    model->slowFrames = 0;
    model->requestedFrame = 0;
    model->submittedFrame = 0;
    model->textureSet = 0;
    model->scale = 1.0f;
    setOrigin(&model->localMin);
    setOrigin(&model->localMax);
    model->unknownC0 = 0;
    setOrigin(&model->position);
    setOrigin(&model->origin);
    zeroVector(&model->rotation);
    copyMatrix(&model->transform, &identity);
    for (int i = 0; i < 4; ++i)
        model->nearest[i] = 0;
    model->lightIndex = 1;
    model->ambientIndex = 0;
    setOrigin(&model->ambient);
    copyVector(&model->lightScale, &defaultLightScale);
    model->unknown40 = 0;
    model->parent = 0;
    model->parentJoint = 0;
    model->attachmentMode = 0;
    if (gameFlags & SplitScreen) {
        // The second view records survive initialisation in this mode.
    } else {
        model->viewData[1][1] = 0;
        model->viewData[1][0] = 0;
    }
    if (lighting) {
        checkModelResource(lighting);
        model->alternate = lighting;
        model->highlightData = 0;
        model->flags |= 2;
    } else {
        model->alternate = 0;
        model->highlightData = 0;
    }
    model->jointCount = 31;
    resourcePool.allocate((void **)&model->joints, 34 * sizeof(JointPose));
    memset(model->joints, 0, sizeof(JointPose));
    setOrigin(&model->localMin);
    setOrigin(&model->localMax);
    model->farLimit = 10000.0f;
}

// These checks are unrolled in both the initial load and the swap path.
#define ADD_CHANNEL(index, bit) \
    if (modelResources[id].flags & bit) { \
        model->channels[index] = createModelChannel(id, index, model); \
        model->renderFlags |= bit; \
    }

int setActorAppearance(ModelLighting *model, int id)
{
    int i;
    Model *actorModel = model->instance;
    Model *original;
    if (modelResources[id].flags & ModelUnavailable)
        return 0;
    if (!(modelResources[id].flags & ModelReady))
        return 0;
    if (model->unknownC0)
        model->unknownC0 = 0;
    for (i = 0; i < 4; ++i) {
        ModelChannel *channel = model->channels[i];
        if (channel)
            releaseModelChannel(channel);
        model->channels[i] = 0;
    }
    resetAppearance(model, modelResources[id].parts, modelResources[id].lighting);
    original = modelResources[id].model;
    actorModel->releaseAttachments();
    copyModelParts(actorModel, original);
    model->motion = actorModel->animation;
    model->modelId = id;
    model->resource = modelResources[id].model;
    model->flags |= 4;
    ADD_CHANNEL(Eyes, 1)
    ADD_CHANNEL(Mouth, 2)
    ADD_CHANNEL(RightHand, 4)
    ADD_CHANNEL(LeftHand, 8)
    if (modelResources[id].flags & 16)
        model->renderFlags |= 0x100;
    return 1;
}

int loadActorModel(ModelLighting *model, int id, int option)
{
    if (modelResources[id].flags & ModelUnavailable)
        return 0;
    if (!(modelResources[id].flags & ModelReady))
        return 0;
    int i = 0;
    for (; i < 4; ++i) {
        int part = modelResources[id].parts[i];
        initActorModel(model, (void *)(long)part, modelResources[id].lighting);
        break;
    }
    model->modelId = id;
    model->resource = modelResources[id].model;
    if (modelResources[id].model) {
        Model *original = modelResources[id].model;
        model->instance = acquireModel();
        Model *actorModel = model->instance;
        if (!actorModel->open(graphicsDevice, modelFiles[original->resourceId].mesh)) {
            releaseModel(model->instance);
            return 0;
        }
        if (modelFiles[id].motion && modelResources[id].animations) {
            if (!actorModel->loadMotion(modelFiles[id].motion, 0)) {
                releaseModel(model->instance);
                return 0;
            }
        }
        if (actorModel->hasChannel("Eyes", -1, -1))
            modelResources[id].flags |= 1;
        if (actorModel->hasChannel("Mouth", -1, -1))
            modelResources[id].flags |= 2;
        if (actorModel->hasChannel("RHand", -1, -1))
            modelResources[id].flags |= 4;
        if (actorModel->hasChannel("LHand", -1, -1))
            modelResources[id].flags |= 8;
        model->motion = actorModel->animation;
    } else {
        model->instance = 0;
        return 0;
    }
    model->channels[0] = 0;
    model->channels[1] = 0;
    model->channels[2] = 0;
    model->channels[3] = 0;
    model->flags |= 4;
    ADD_CHANNEL(Eyes, 1)
    ADD_CHANNEL(Mouth, 2)
    ADD_CHANNEL(RightHand, 4)
    ADD_CHANNEL(LeftHand, 8)
    if (modelResources[id].flags & 16)
        model->renderFlags |= 0x100;
    return 1;
}

#undef ADD_CHANNEL

void releaseLegacyModel(ModelLighting *model)
{
    ModelChannel *current;
    int i;
    if (model->format == OldModel && !model->legacyShared) {
        LegacyModel *mesh = (LegacyModel *)model->instance;
        mesh->close(0);
        releaseLegacyInstance(mesh);
    }
    if (model->format == NewModel) {
        releaseActorModel(model);
        return;
    }
    if (model->base) {
        model->base = 0;
        model->resource = 0;
        if (model->joints) {
            resourcePool.release((void **)&model->joints);
            model->joints = 0;
        }
        for (i = 0; i < 4; ++i) {
            current = model->channels[i];
            model->channels[i] = 0;
        }
    }
}

void releaseActorModel(ModelLighting *model)
{
    ModelChannel *current;
    int i, row;
    if (model->format != NewModel) {
        releaseLegacyModel(model);
        return;
    }
    if (model->base) {
        model->base = 0;
        model->resource = 0;
        for (row = 0; row < 2; ++row)
            for (i = 0; i < 2; ++i)
                if (model->viewData[row][i])
                    model->viewData[row][i] = 0;
        if (model->joints) {
            resourcePool.release((void **)&model->joints);
            model->joints = 0;
        }
        if (model->highlightData)
            model->highlightData = 0;
        if (model->unknownC0)
            model->unknownC0 = 0;
        for (i = 0; i < 4; ++i) {
            current = model->channels[i];
            if (current)
                releaseModelChannel(current);
            model->channels[i] = 0;
        }
    }
    releaseModel(model->instance);
    clearActiveAttachments();
}
