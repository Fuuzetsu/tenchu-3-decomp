#include "model_motion.h"
#include "game_state.h"
#include "linkage.h"
#include "math_api.h"

extern "C" void *memcpy(void *out, const void *source, unsigned size);

DATA_SECTION Vec4 emptyMin = {100000.0f, 100000.0f, 100000.0f, 1.0f};
DATA_SECTION Vec4 emptyMax = {-100000.0f, -100000.0f, -100000.0f, 1.0f};

void minVector(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    if (b->x > a->x)
        out->x = a->x;
    else
        out->x = b->x;
    if (b->y > a->y)
        out->y = a->y;
    else
        out->y = b->y;
    if (b->z > a->z)
        out->z = a->z;
    else
        out->z = b->z;
    if (b->w > a->w)
        out->w = a->w;
    else
        out->w = b->w;
}

void maxVector(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    if (a->x > b->x)
        out->x = a->x;
    else
        out->x = b->x;
    if (a->y > b->y)
        out->y = a->y;
    else
        out->y = b->y;
    if (a->z > b->z)
        out->z = a->z;
    else
        out->z = b->z;
    if (a->w > b->w)
        out->w = a->w;
    else
        out->w = b->w;
}

void updateJointBounds(ModelLighting *model)
{
    int bone, count = 1;
    copyVector(&model->localMin, &emptyMin);
    copyVector(&model->localMax, &emptyMax);
    // The extra two output slots repeat joints 10 and 11.
    if (model->jointCount > 1)
        count = 33;
    for (bone = 0; bone < count; ++bone) {
        if (!bone)
            updateJointWorld(model, &model->joints[bone], 0);
        else
            updateJointWorld(model, &model->joints[bone], 1);
    }
    subtractPositionInPlace(&model->localMin, &model->position);
    subtractPositionInPlace(&model->localMax, &model->position);
}

void updateJointWorld(ModelLighting *model, JointPose *pose, int bounds)
{
    ApiMatrix spin, rx;
    apiRotateX(&rx, model->rotation.x);
    apiRotateY(&spin, model->rotation.y);
    rx *= spin;
    rx.rows[3].x = model->position.x;
    rx.rows[3].y = model->position.y;
    rx.rows[3].z = model->position.z;
    if (!(pose->flags & WorldReady)) {
        static_cast<Matrix4 &>(spin) = pose->current;
        spin = spin * rx;
        assignMatrix(&pose->world, &spin);
        if (bounds) {
            minVector(&model->localMin, &model->localMin, &pose->world.rows[3]);
            maxVector(&model->localMax, &model->localMax, &pose->world.rows[3]);
        }
        pose->flags |= WorldReady;
    }
}

int updateModelPose(ModelLighting *model)
{
    Model *mesh = model->instance;
    int total = 1;
    model->motionFlags &= ~BlendComplete;
    BoneDescription *vertices = mesh->skeleton;
    switch (gameMode) {
    case InMission:
    case 4:
    case SkillDemonstration:
        mesh->floorHeight = -modelFloorHeight(&model->position, 10.0f);
        break;
    default:
        mesh->floorHeight = -100000.0f;
    }

    if (!(model->motionFlags & NoMotion)) {
        ApiMatrix spin, rx;
        model->lastFrame = (float)mesh->motionLength() - 1.0f;
        mesh->advanceMotion();
        apiRotateX(&rx, 0.0f - model->rotation.x);
        apiRotateY(&spin, model->rotation.y);
        rx *= spin;
        rx.rows[3].x = model->position.x;
        rx.rows[3].y = 0.0f - model->position.y;
        rx.rows[3].z = model->position.z;
        mesh->setWorld(&rx);
    }
    {
        JointPose *parts = model->joints;
        if (model->jointCount > 1)
            total = 33;
        int jointIndex;
        for (jointIndex = 0; jointIndex < total; ++jointIndex) {
            ApiMatrix pose;
            mesh->boneMatrix(&pose, jointIndex);
            if (jointIndex == 31)
                mesh->boneMatrix(&pose, 10);
            if (jointIndex == 32)
                mesh->boneMatrix(&pose, 11);
            pose.rows[1].x *= -1.0f;
            pose.rows[1].z *= -1.0f;
            pose.rows[0].y *= -1.0f;
            pose.rows[2].y *= -1.0f;
            pose.rows[3].y *= -1.0f;
            memcpy(&parts[jointIndex].current, &pose, sizeof(pose));
            if (!mesh->blending)
                parts[jointIndex].weight = 1.0f;
            parts[jointIndex].flags &= ~WorldReady;
        }
    }

    if (model->renderFlags & 0x800) {
        if (model->modelId == 54) {
            adjustModel54Pose(model);
        } else {
            adjustSpecialPose(model);
            mesh->setSpecialPose(1);
        }
    } else {
        mesh->setSpecialPose(0);
    }
    updateJointBounds(model);
    if (model->joints[0].weight >= 1.0f) {
        model->motionFlags |= BlendComplete;
        model->motionFlags &= ~(DisableTranslation | SkipRootBlend | SkipJointOneBlend);
        return 1;
    }
    model->motionFlags &= ~BlendComplete;
    return 0;
}
