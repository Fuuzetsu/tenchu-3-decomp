#include "block_pool.h"
#include "model_motion.h"
#include "view.h"

extern Vec4 defaultLightScale;

void initLegacyJoints(const JointLink *links, const JointOffset *offsets,
                      unsigned short count, JointPose *poses)
{
    const JointLink *link = links;
    JointPose *joint = poses;
    JointPose *donor;
    int i;
    if (count <= 1) {
        joint->parent = (JointPose *)-1;
        joint->flags = 0;
        copyMatrix(&joint->current, &identity);
        copyMatrix(&joint->world, &joint->current);
        setOrigin(&joint->position);
        setOrigin(&joint->velocity);
        return;
    }
    for (i = 0; i < count; ++i) {
        if (link->parent == 0xffff)
            joint->parent = (JointPose *)-1;
        else
            joint->parent = &poses[link->parent];
        joint->flags = 0;
        copyMatrix(&joint->current, &identity);
        copyMatrix(&joint->world, &joint->current);
        joint->position.x = joint->velocity.x = offsets->x;
        joint->position.y = joint->velocity.y = offsets->y;
        joint->position.z = joint->velocity.z = offsets->z;
        joint->velocity.w = 1.0f;
        joint->position.w = 1.0f;
        ++offsets;
        ++joint;
        ++link;
    }
    joint = &poses[31];
    donor = &poses[10];
    joint->parent = donor->parent;
    joint->flags = 0;
    copyVector(&joint->position, &donor->position);
    copyVector(&joint->velocity, &donor->velocity);
    joint = &poses[32];
    donor = &poses[11];
    joint->parent = &poses[31];
    joint->flags = 0;
    copyVector(&joint->position, &donor->position);
    copyVector(&joint->velocity, &donor->velocity);
}

void initSharedModel(ModelLighting *model, const int *offset, unsigned variant,
                     LegacyModel *mesh, int mode)
{
    int capacity = 1;
    int first = 1;
    int i;
    model->sortKey = 0;
    model->drawType = 1;
    model->next = 0;
    model->previous = (ModelDrawNode *)-1;
    model->base = (void *)-1;
    model->resource = (void *)-1;
    if (variant != 0xffff) {
        if (variant > 1)
            variant = 0;
    } else {
        variant = 0;
    }
    model->format = OldModel;
    model->frame = 0;
    model->flags = 0;
    model->motionFlags = NoMotion;
    model->modelId = 0x800;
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
    for (i = 0; i < 4; ++i)
        model->nearest[i] = 0;
    model->lightIndex = 1;
    model->ambientIndex = 0;
    copyVector(&model->lightScale, &defaultLightScale);
    model->unknown40 = 0;
    model->parent = 0;
    model->parentJoint = 0;
    model->attachmentMode = 0;
    model->jointCount = 1;
    model->alternate = 0;
    model->highlighted = 1;
    model->viewData[0][0] = 0;
    model->viewData[0][1] = 0;
    model->viewData[1][0] = 0;
    model->viewData[1][1] = 0;
    resourcePool.allocate((void **)&model->joints, capacity * sizeof(JointPose));
    initLegacyJoints(0, 0, model->jointCount, model->joints);
    model->farLimit = 100.0f;
    model->legacy = mesh;
    model->legacyShared = 1;
}
