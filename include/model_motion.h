#pragma once

#include "model.h"

enum ModelFormat { OldModel = 0x6d444c4f, NewModel = 0x6d57454e };
enum MotionFlag {
    HoldFinalFrame = 1, DisableMotion = 2, ReachedLastFrame = 4,
    BlendComplete = 8, DisableTranslation = 16, FixedTransform = 32,
    SkipJointOneBlend = 0x100, SkipRootBlend = 0x200, NoMotion = 0x80000000
};

// Two-byte alignment also covers clips starting between word boundaries.
#pragma pack(push, 2)
struct MotionHeader {
    unsigned tag;
    short jointCount, frames;
    unsigned unknown08, unknown0c;
};

struct MotionTracks : MotionHeader {
    unsigned offsets[31];
};
#pragma pack(pop)

struct MotionTrack {
    unsigned char animatedPosition, animatedRotation;
    MotionKey position;
    MotionKey rotation;
};

enum JointFlag { WorldReady = 1, JointBounced = 2, JointStopped = 4 };

struct JointPose {
    unsigned short flags;
    unsigned short unknown02;
    JointPose *parent;
    union { float weight; unsigned weightBits; };
    union { float step; unsigned stepBits; };
    Vec4 position, velocity, unknown30, unknown40;
    Matrix4 current, world;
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

const MotionTrack *motionTrack(const unsigned char *bank, int index, int joint);
int hasPositionKeys(const unsigned char *bank, int index, int joint);
int hasRotationKeys(const unsigned char *bank, int index, int joint);
const MotionKey *rotationKeys(const unsigned char *bank, int index, int joint);
const MotionKey *positionKeys(const unsigned char *bank, int index, int joint);
int externalKeyIndex(int joint, int position);
void packRotation(MotionKey *key, const ApiQuaternion *rotation);
void unpackRotation(ApiQuaternion *rotation, const MotionKey *key);
void unpackExternalRotation(ApiQuaternion *rotation, const MotionKey *key);
void packPosition(MotionKey *key, const ApiVector3 *position);
void unpackPosition(ApiVector3 *position, const MotionKey *key);
void unpackExternalPosition(ApiVector3 *position, const MotionKey *key);

struct JointLink { unsigned short index, parent; };
struct JointOffset { float x, y, z; };

void initLegacyJoints(const JointLink *links, const JointOffset *offsets,
                      unsigned short count, JointPose *poses);
void initSharedModel(ModelLighting *model, const int *offset, unsigned variant,
                     LegacyModel *mesh, int mode);
void initStageProp(ModelLighting *model, const int *offset, unsigned variant,
                   LegacyModel *mesh, int mode);
void initLegacyFile(ModelLighting *model, const int *offset, unsigned variant,
                    const char *path, signed char mode);
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant,
                    int file, signed char mode);
void releaseLegacyModel(ModelLighting *model);

int stageBoundsOutsideView(const ApiVector3 &minimum, const ApiVector3 &maximum);
void attachBonePosition(ModelBone *bones, const BoneDescription *skeleton, int index);
void sampleMotionPosition(Vec4 *out, int bank, int clip, int frame);
int actorMotionPosition(Vec4 *out, int bank, ModelLighting *model, int clip, int frame);

void resetJointWorld(ModelLighting *model);
void initMotionAtOffset(ModelLighting *model, unsigned char *bank, unsigned offset);
void initBaseMotion(ModelLighting *model, unsigned offset);

void markMotionBank(unsigned char *bank);
