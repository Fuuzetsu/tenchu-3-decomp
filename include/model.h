#pragma once

#include "lighting.h"
#include "math_api.h"

struct ModelMaterial {
    unsigned char unknown00[0xd];
    unsigned char option;
    unsigned char unknown0e[6];
    signed char variant;
    unsigned char unknown15[2];
    char name[0x30];
    unsigned char unknown47;
    unsigned keys;
};

struct ModelGroup {
    unsigned char unknown00[8];
    int materialCount, bufferCount;
    unsigned char unknown10[4];
    void *primary, *secondary, *indices;
    void *buffers[0x78];
    ModelMaterial materials[30];
};

struct ModelBlend {
    int from, to;
    float weight;
};

struct MotionKey {
    short x, y, z, w;
};

struct BoneDescription {
    char name[0x40];
    ApiMatrix inverseBind;
    unsigned char unknown80[0x30];
    ApiVector3 position;
    int unknownbc;
    ApiVector3 externalPosition;
    signed char parent;
    unsigned char unknowncd[2];
    signed char paletteIndex, joint;
    unsigned char unknownd1[0xf];
};

struct ModelBone {
    ApiMatrix transform;
    ApiQuaternion rotation;
    MotionKey position, adjustment;
    signed char translation, blend;
    signed char evaluated;
    unsigned char unknown63[0xd];
};

struct Model {
    void *device;
    unsigned char unknown04[12];
    ApiMatrix world;
    float depth;
    unsigned char poolIndex;
    unsigned char unknown55[9];
    signed char specialPose;
    unsigned char unknown5f[8];
    signed char groupCount;
    unsigned char unknown68[4];
    ApiVector3 minimum, maximum;
    float floorHeight;
    ModelGroup *groups;
    const char *path;
    unsigned char unknown90[4];
    signed char attachmentCount;
    unsigned char unknown95[3];
    struct ModelAttachment *attachments[30];
    ModelBlend blends[30];
    void *buffers[32];
    signed char bufferCount;
    unsigned char unknown2f9[0x32a - 0x2f9];
    signed char paletteCount;
    unsigned char unknown32b[5];
    ApiMatrix palette[24];
    unsigned char *animation;
    unsigned char unknown934[4];
    BoneDescription *skeleton;
    unsigned char unknown93c[4];
    ModelBone bones[35];
    signed char boneCount, ended, loop, unknown1893;
    short frame, motionIndex, bankId, unknown189a;
    float time, speed, baseSpeed;
    short frameCount;
    signed char applyMotion, newMotion, unknown18ac, blending;
    unsigned char unknown18ae[2];
    ApiVector3 rootPosition;
    float unknown18bc;
    float blendTime;
    signed char blendFrames, blendEnabled;
    short previousMotion, previousFrame, unknown18ca;
    unsigned char *previousBank;
    signed char externalBank;
    unsigned char unknown18d1[3];
    struct MotionHeader *externalMotion;
    int resourceId, slot;
    unsigned char unknown18e0[0x10];

    void selectMotion(int index);
    void advanceMotion();
    void advanceExternalMotion();
    void resetBones();
    void evaluateBone(int index);
    void evaluateExternalBone(int index);
    void updateBounds();
    void setBlendFrames(int frames);
    void setLoop(int enabled);
    int loops();
    void setWorld(const Matrix4 *matrix);
    int motionLength();
    void boneMatrix(Matrix4 *out, int joint);
    void bonePosition(Vec4 *out, int joint);
    void shiftBones(float distance);
    void updatePalette(const ApiMatrix *transform, int joint);
    void setMotionEnabled(int enabled);
    void setSpecialPose(int enabled);
    void setJointBlend(int enabled, int joint);
    void setJointTranslation(int enabled, int joint);

    void setMaterialOption(const char *name, unsigned char value);
    int hasChannel(const char *name, int variant, int key);
    int setChannel(const char *name, int from, int to, float weight, int unused);
};

struct ModelResource {
    Model *model;
    void *lighting;
    unsigned char *animations;
    unsigned flags;
    int parts[4];
    int unknown20[2], unknown28, unknown2c, unknown30, unknown34;
    int unknown38[9], unknown5c[9], unknown80[9], unknowna4[9];
    int unknownc8[2], unknownd0[2], unknownd8[7], unknownf4[7];
};

enum { ModelResourceCount = 107, ModelUnavailable = 0x10000, ModelReady = 0x20000 };
extern ModelResource modelResources[ModelResourceCount];
extern int modelView;
void resetModelResources();
unsigned char *animationBank(int id);
Model *getModel(unsigned id);
int modelReady(int id);

struct ModelFiles {
    const char *mesh;
    const char *motion;
    const char *alternate;
    const char *texture;
};

extern const ModelFiles modelFiles[ModelResourceCount];
void swapModelResources(int first, int second);
