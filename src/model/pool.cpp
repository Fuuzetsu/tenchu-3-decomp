#include "model_pool.h"

extern "C" void *memset(void *out, int value, unsigned size);
extern "C" void *memcpy(void *out, const void *in, unsigned size);

Model *ModelPool::acquire()
{
    int i;
    for (i = 0; i < 80; ++i) {
        if (!instances[i].device && !instances[i].animation) {
            instances[i].poolIndex = i;
            return &instances[i];
        }
    }
    return 0;
}

void ModelPool::release(Model *model)
{
    memset(model, 0, sizeof(*model));
}

BoneDescription *ModelPool::acquireSkeleton()
{
    int i;
    for (i = 0; i < 20; ++i)
        if (!skeletons[i][0].name[0])
            return skeletons[i];
    return 0;
}

void ModelPool::releaseSkeleton(BoneDescription *skeleton)
{
    memset(skeleton, 0, sizeof(*skeleton));
}

ModelGroup *ModelPool::acquireGroups()
{
    int i;
    for (i = 0; i < 20; ++i)
        if (!groups[i][0].vertexCount)
            return groups[i];
    return 0;
}

void ModelPool::releaseGroups(ModelGroup *group)
{
    memset(group, 0, sizeof(*group));
}

ModelAttachment *ModelPool::acquireAttachment()
{
    int i;
    for (i = 0; i < 80; ++i)
        if (!attachments[i].vertexCount)
            return &attachments[i];
    return 0;
}

void ModelPool::releaseAttachment(ModelAttachment *part)
{
    memset(part, 0, sizeof(*part));
}

Model *acquireModel()
{
    Model *model = modelPool.acquire();
    return model;
}

void releaseModel(Model *model)
{
    if (model)
        model->~Model();
    modelPool.release(model);
}

int Model::releaseAttachments()
{
    int i;
    for (i = 0; i < attachmentCount; ++i)
        modelPool.releaseAttachment(attachments[i]);
    return 1;
}

void copyModelParts(Model *out, const Model *source)
{
    out->groupCount = source->groupCount;
    out->groups = source->groups;
    out->skeleton = source->skeleton;
    out->boneCount = source->boneCount;
    out->paletteCount = source->paletteCount;
    out->attachmentCount = source->attachmentCount;
    int i;
    for (i = 0; i < out->attachmentCount; ++i) {
        out->attachments[i] = modelPool.acquireAttachment();
        memcpy(out->attachments[i], source->attachments[i], sizeof(ModelAttachment));
    }
}
