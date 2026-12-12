#include "model_motion.h"
#include "linkage.h"

extern "C" int strcmp(const char *left, const char *right);

DATA_SECTION signed char boneToJoint[103] = {};
DATA_SECTION signed char jointToBone[50] = {};
DATA_SECTION int jointMapReady = 0;

void mapModelJoints(BoneDescription *bones)
{
    int i;
    if (!jointMapReady) {
        for (i = 0; i < 50; ++i)
            jointToBone[i] = 0;
        for (i = 0; i < 103; ++i) {
            boneToJoint[i] = identifyJoint(bones[i].name);
            if (boneToJoint[i] >= 0)
                jointToBone[boneToJoint[i]] = i;
        }
        jointMapReady = 1;
    }
}

int identifyJoint(const char *name)
{
    if (!strcmp(name, "root"))
        return 0;
    if (!strcmp(name, "EX-00"))
        return 1;
    if (!strcmp(name, "EX-01"))
        return 2;
    if (!strcmp(name, "EX-02"))
        return 3;
    if (!strcmp(name, "EX-03"))
        return 4;
    if (!strcmp(name, "EX-04"))
        return 5;
    if (!strcmp(name, "EX-05"))
        return 6;
    if (!strcmp(name, "EX-06"))
        return 7;
    if (!strcmp(name, "00-jnt"))
        return 8;
    if (!strcmp(name, "01-jnt"))
        return 9;
    if (!strcmp(name, "02-jnt"))
        return 10;
    if (!strcmp(name, "03-jnt"))
        return 11;
    if (!strcmp(name, "04-jnt"))
        return 12;
    if (!strcmp(name, "05-jnt"))
        return 13;
    if (!strcmp(name, "06-jnt"))
        return 14;
    if (!strcmp(name, "07-jnt"))
        return 15;
    if (!strcmp(name, "08-jnt"))
        return 16;
    if (!strcmp(name, "09-jnt"))
        return 17;
    if (!strcmp(name, "10-jnt"))
        return 18;
    if (!strcmp(name, "11-jnt"))
        return 19;
    if (!strcmp(name, "12-jnt"))
        return 20;
    if (!strcmp(name, "13-jnt"))
        return 21;
    if (!strcmp(name, "14-jnt"))
        return 22;
    if (!strcmp(name, "15-jnt"))
        return 23;
    if (!strcmp(name, "16-jnt"))
        return 24;
    if (!strcmp(name, "17-jnt"))
        return 25;
    if (!strcmp(name, "18-jnt"))
        return 26;
    if (!strcmp(name, "19-jnt"))
        return 27;
    if (!strcmp(name, "20-jnt"))
        return 28;
    if (!strcmp(name, "21-jnt"))
        return 29;
    if (!strcmp(name, "22-jnt"))
        return 30;
    return -1;
}

void Model::setLoop(int enabled)
{
    loop = enabled;
}

int Model::loops()
{
    return loop;
}

void Model::setWorld(const Matrix4 *matrix)
{
    static_cast<Matrix4 &>(world) = *matrix;
}

int Model::motionLength()
{
    if (animation)
        return frameCount;
    return 0;
}

void Model::boneMatrix(Matrix4 *out, int joint)
{
    int index = jointToBone[joint];
    *out = bones[index].transform;
}

void Model::setMotionEnabled(int enabled)
{
    applyMotion = enabled;
}

void Model::setSpecialPose(int enabled)
{
    specialPose = enabled;
}

void Model::setJointBlend(int enabled, int joint)
{
    bones[jointToBone[joint]].blend = enabled;
}

void Model::setJointTranslation(int enabled, int joint)
{
    bones[jointToBone[joint]].translation = enabled;
}

void Model::bonePosition(Vec4 *out, int joint)
{
    int index = jointToBone[joint];
    out->x = bones[index].transform.rows[3].x;
    out->y = bones[index].transform.rows[3].y;
    out->z = bones[index].transform.rows[3].z;
    out->w = 1.0f;
}

void Model::shiftBones(float distance)
{
    int i;
    for (i = 0; i < boneCount; ++i)
        bones[i].transform.rows[3].y += distance;
    for (i = 0; i < paletteCount; ++i)
        palette[i].rows[3].y += distance;
}

void Model::updatePalette(const ApiMatrix *transform, int joint)
{
    int bone = jointToBone[joint];
    int slotIndex = skeleton[bone].paletteIndex;
    palette[slotIndex] = skeleton[bone].inverseBind;
    palette[slotIndex] *= *transform;
}
