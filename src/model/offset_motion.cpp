#include "model_draw.h"
#include "model_motion.h"

// The game has a second copy of setJointMatrices for the attachment callers.
void resetJointWorld(ModelLighting *model)
{
    JointPose *pose = model->joints;
    int i;
    for (i = 0; i < model->jointCount; ++i) {
        copyMatrix(&pose->world, &model->transform);
        ++pose;
    }
}

void initMotionAtOffset(ModelLighting *model, unsigned char *bank, unsigned offset)
{
    Model *mesh = model->instance;
    if (offset == -1) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }
    model->motionFlags &= ~(NoMotion | ReachedLastFrame);
    model->motionFrameBits = 0;
    model->frame = -1;
    model->motion = bank + offset;
    model->motionData = model->motion + sizeof(MotionHeader);
    model->lastFrame = (float)((((MotionHeader *)model->motion)->frames - 1) & 0x7ffe);
    if (mesh->animation != bank) {
        // An empty comparison preserves the retail register order.
    }
    mesh->externalBank = 1;
    mesh->animation = bank;
    mesh->selectMotion(2);
    stepModelMotion(model, 1);
    setBoundsTransform(&model->transform);
    transformBound(&model->worldMin, &model->localMin);
    transformBound(&model->worldMax, &model->localMax);
}

void initBaseMotion(ModelLighting *model, unsigned offset)
{
    if (!offset) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        setBoundsTransform(&model->transform);
        transformBound(&model->worldMin, &model->localMin);
        transformBound(&model->worldMax, &model->localMax);
        return;
    }
    model->motionFlags &= ~(NoMotion | ReachedLastFrame);
    model->motionFrameBits = 0;
    model->frame = -1;
    model->motion = (unsigned char *)model->base + offset;
    model->motionData = model->motion + sizeof(MotionHeader);
    model->lastFrame = (float)((((MotionHeader *)model->motion)->frames - 1) & 0x7ffe);
    advanceModelAnimation(model);
}
