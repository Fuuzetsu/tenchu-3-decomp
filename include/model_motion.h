#pragma once

#include "model.h"

enum ModelFormat { OldModel = 0x6d444c4f, NewModel = 0x6d57454e };
enum MotionFlag {
    HoldFinalFrame = 1, DisableMotion = 2, ReachedLastFrame = 4,
    BlendComplete = 8, DisableTranslation = 16, FixedTransform = 32,
    SkipJointOneBlend = 0x100, SkipRootBlend = 0x200, NoMotion = 0x80000000
};

struct MotionHeader {
    unsigned tag;
    short jointCount, frames;
    unsigned unknown08, unknown0c;
};

struct JointPose {
    unsigned short flags;
    unsigned char unknown02[6];
    union { float weight; unsigned weightBits; };
    union { float step; unsigned stepBits; };
    Matrix4 previous, current, world;
};

struct BoneDescription {
    char name[0xe0];
};

extern signed char boneToJoint[103], jointToBone[50];
extern int jointMapReady;
int identifyJoint(const char *name);
void mapModelJoints(BoneDescription *bones);
int motionCount(const unsigned char *bank);
void setModelBank(Model *model, int bank);
void blendModelBank(Model *model, unsigned char *bank, int frames);

void initLegacyMotion(ModelLighting *model, int bank, unsigned offset);
void initBankMotion(ModelLighting *model, int bank, unsigned index);
void initExternalMotion(ModelLighting *model, unsigned char *bank, unsigned index);
int blendExternalMotion(ModelLighting *model, unsigned char *bank, unsigned index, int frames);
int prepareModelBlend(ModelLighting *model, int frames);
int stepModelMotion(ModelLighting *model, int initial);
int updateModelPose(ModelLighting *model);
void updateModelOrigin(ModelLighting *model);
void setJointMatrices(ModelLighting *model);
void attachmentMatrix(Matrix4 *out, ModelLighting *parent, int joint, int mode);

void minVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
void maxVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
float modelFloorHeight(const Vec4 *position, float offset);
void updateJointWorld(ModelLighting *model, JointPose *pose, int bounds);
void updateJointBounds(ModelLighting *model);
void adjustSpecialPose(ModelLighting *model);
void adjustModel54Pose(ModelLighting *model);

extern ApiMatrix modelViewTransform;
const MotionHeader *motionHeader(const unsigned char *bank, int index);
short motionFrames(const unsigned char *bank, int index);
int boundsOutsideView(const ApiVector3 &minimum, const ApiVector3 &maximum);
