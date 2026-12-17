#pragma once

#include "game_math.h"

enum {
    LightCount = 64,
    FirstDynamicLight = 48,
    DynamicLightCount = 16,
    FirstAreaLight = 4,
    AreaLightEnd = 26,
    VolumeCount = 32
};

// The on-disc form packs radius and control bytes in the two W components.
struct LightPreset {
    float x, y, z, radius;
    float red, green, blue;
    unsigned char enabled, mode;
    unsigned short flags;
};

enum { AreaLightLimit = 21 };
struct AreaLightEntry {
    float distance;
    LightPreset *preset;
    unsigned unknown08;
};

struct AreaLights {
    int count;
    AreaLightEntry entries[AreaLightLimit];
};

extern AreaLights areaLights;

struct VolumePreset {
    float x, y, z;
    float radius, minY;
    unsigned mask;
};

struct StageLighting {
    Vec4 ambient;
    LightPreset *lights;
    VolumePreset *volumes;
    unsigned short lightCount, volumeCount;
};

struct Light {
    Vec4 position, color;
    float radius;
    int enabled, type;
    unsigned flags;
};

struct LightVolume {
    Vec4 position;
    float radius, minY;
    unsigned mask;
    int radiusSquared;
};

extern StageLighting stageLighting[35];
extern Light lights[LightCount];
extern Vec4 ambientColors[LightCount];
extern LightVolume lightVolumes[VolumeCount];
extern int dynamicLightCount;
extern int lightUpdate, volumeUpdate;

void resetLights();
int loadLightVolume(int index, const VolumePreset *volume);
int inLightVolume(const Vec4 *point);
void loadStageLighting(int stage);
int loadLight(int index, const LightPreset *source);
void clearDynamicLights();
int addDynamicLight(const Vec4 *position, const Vec4 *color, float radius, int enabled, unsigned flags);
int setLight(int index, const Vec4 *position, const Vec4 *color, float radius, int enabled, unsigned flags);
int setLightColor(int index, const Vec4 *color);
int enableLight(int index, int enabled);
int setAmbientColor(int index, const Vec4 *color);
void loadAreaLights(const LightPreset *source, int *index, int count);
void disableRemainingLights(int *index);
void clearAreaLights();

struct ModelDrawNode {
    unsigned sortKey;
    unsigned short drawType, drawMode;
    ModelDrawNode *next, *previous;
};

struct ModelLighting : ModelDrawNode {
    union { void *viewData[2][2]; void *viewSlots[4]; };
    void *resource, *base;
    struct JointPose *joints;
    unsigned char *motion, *motionData;
    void *alternate;
    union { void *highlightData; int highlighted; };
    float farLimit;
    void *unknown40;
    ModelLighting *parent;
    unsigned unknown48;
    unsigned flags;
    unsigned motionFlags;
    union { float motionFrame; unsigned motionFrameBits; };
    float lastFrame, motionSpeed;
    int frame;
    float cameraDistanceSquared;
    float lookYaw, lookPitch;
    Vec4 position;
    union { Vec4 rotation; float rotationAxis[4]; };
    Vec4 origin, lightScale;
    struct ModelChannel *channels[4];
    void *unknownC0;
    union {
        struct { unsigned char unknownC4[0xc]; int detailPart; };
        int channelParts[4];
    };
    unsigned renderFlags;
    unsigned short modelId;
    unsigned short attachmentMode, parentJoint, textureSet;
    Vec4 localMin, localMax, worldMin, worldMax;
    Matrix4 transform;
    union {
        unsigned short nearest[4];
        unsigned nearestPair;
        struct { unsigned short nearby[2], lightIndex, unknown166; };
    };
    unsigned short slowFrames, jointCount;
    unsigned format;
    float scale;
    unsigned requestedFrame, submittedFrame;
    unsigned char viewDetail[2];
    unsigned short ambientIndex;
    union { struct Model *instance; struct LegacyModel *legacy; };
    Vec4 ambient;
    int legacyShared;
};

void selectStageLights(ModelLighting *model, int stage, int alternate);
void nearestLights(ModelLighting *model, float *strength, const Vec4 *position);

int loadActorModel(ModelLighting *model, int id, int option);
int setActorAppearance(ModelLighting *model, int appearance);
int drawActorModel(ModelLighting *model, int mode);
void releaseActorModel(ModelLighting *model);
void initModelAnimation(ModelLighting *model, int bank, int offset);

int blendModelAnimation(ModelLighting *model, int bank, unsigned offset, int frames);
int updateModelBlend(ModelLighting *model);
int advanceModelAnimation(ModelLighting *model);
void jointPosition(Vec4 *position, ModelLighting *model, int joint);
int blendModelChannel(ModelLighting *model, int channel, int key, float duration);
void playModelChannel(ModelLighting *model, int channel, int sequence, int option);
