#include "model_motion.h"
#include "linkage.h"
#include "screen.h"
#include "view.h"

DATA_SECTION float motionRates[8] = {
    1.0f, 0.4f, 0.3f, 0.2f, 0.1f, 0.03125f, 0.015625f, 0.0078125f
};

void setJointMatrices(ModelLighting *model)
{
    JointPose *pose = model->joints;
    int i;
    for (i = 0; i < model->jointCount; ++i) {
        copyMatrix(&pose->world, &model->transform);
        ++pose;
    }
}

int stepModelMotion(ModelLighting *model, int initial)
{
    Model *actor = model->instance;
    int playing = 1;
    int bone;
    Matrix4 basis;
    if (!(model->motionFlags & FixedTransform)) {
        applyRotationX(&model->transform, &identity, model->rotation.x);
        applyRotationY(&model->transform, &model->transform, model->rotation.y);
        setTranslation(&model->transform, &model->position);
        if (model->parent) {
            attachmentMatrix(&basis, model->parent, model->parentJoint, model->attachmentMode);
            multiplyMatrices(&model->transform, &basis, &model->transform);
        }
    }
    if (model->motionFlags & NoMotion) {
        for (bone = 0; bone < model->jointCount; ++bone)
            copyMatrix(&model->joints[bone].world, &model->transform);
    } else {
        actor->speed = actor->baseSpeed;
        if (gameFlags & Timing50Hz)
            actor->speed *= 1.2f;
        if (model->slowFrames) {
            actor->speed *= motionRates[model->slowFrames];
            --model->slowFrames;
        }
        for (bone = 0; bone < model->jointCount; ++bone)
            model->joints[bone].flags &= ~WorldReady;
        if (model->motionFlags & DisableMotion)
            actor->setMotionEnabled(0);
        else
            actor->setMotionEnabled(1);
        if (model->motionFlags & HoldFinalFrame)
            actor->setLoop(0);
        else
            actor->setLoop(1);
        updateModelPose(model);
        if (!actor->ended) {
            model->motionFlags &= ~ReachedLastFrame;
            model->motionFrame = actor->time * 2.0f;
            model->frame = (int)(actor->time * 2.0f);
        }
        if ((model->motionFlags & ReachedLastFrame) && !actor->loops())
            return 1;
        if (actor->ended) {
            if (model->motionFlags & HoldFinalFrame) {
                model->motionFlags |= ReachedLastFrame;
                model->motionFrame = model->lastFrame;
                model->frame = (int)model->motionFrame;
                actor->setLoop(0);
                actor->time = (float)(actor->frameCount - 1) / 2.0f;
                actor->frame = (int)actor->time;
            } else {
                model->motionFrameBits = 0;
                model->frame = 0;
            }
            updateModelOrigin(model);
            return 1;
        }
    }
    updateModelOrigin(model);
    return 0;
}

void updateModelOrigin(ModelLighting *model)
{
    if (model->parent)
        model->origin = model->transform.rows[3];
    else if (model->jointCount > 1)
        jointPosition(&model->origin, model, 1);
    else
        model->origin = model->transform.rows[3];
    model->motionFlags &= ~0x80;
}

int updateModelBlend(ModelLighting *model)
{
    return updateModelPose(model);
}

void jointPosition(Vec4 *position, ModelLighting *model, int joint)
{
    if (!model)
        return;
    if (joint > 33)
        joint = 0;
    JointPose *pose = &model->joints[joint];
    copyVector(position, &pose->world.rows[3]);
}

DATA_SECTION Matrix4 jointAxes = {{{
    {0, 0, -1, 0},
    {0, -1, 0, 0},
    {-1, 0, 0, 0},
    {0, 0, 0, 1}
}}};

struct ModelPart {
    unsigned char unknown00[0x14];
    Matrix4 *bind;
};

void attachmentMatrix(Matrix4 *out, ModelLighting *parent, int joint, int mode)
{
    JointPose *bone;
    int element;
    Matrix4 *basis;
    ModelPart *resource;
    int pointer;
    Matrix4 bind;
    copyMatrix(out, &identity);
    if (!parent)
        return;
    if (parent->jointCount < joint) {
        if (displayFlags & 0x10000)
            joint = 0;
        else
            return;
    }
    bone = &parent->joints[joint];
    switch (mode) {
    case 0:
        switch (joint) {
        default:
            multiplyMatrices(out, &bone->world, &jointAxes);
            break;
        case 0: case 1:
        case 4: case 5: case 6: case 7:
        case 21: case 26:
            copyMatrix(out, &bone->world);
        }
        break;
    case 1:
        copyMatrix(out, &bone->world);
        break;
    case 2:
        pointer = 0;
        for (element = 0; element < 3; ++element) {
            pointer = modelResources[parent->modelId].parts[element];
            if (pointer >= 0)
                break;
        }
        resource = (ModelPart *)(long)pointer;
        basis = &resource->bind[joint];
        copyMatrix(&bind, basis);
        multiplyMatrices(out, &bone->world, &bind);
    }
}
