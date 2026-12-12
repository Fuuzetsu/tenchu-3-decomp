#pragma once

#include "lighting.h"
#include "math_api.h"

struct ModelMaterial {
    unsigned short firstIndex, primitiveCount;
    unsigned firstVertex;
    int vertexCount;
    unsigned char unknown0c;
    signed char option;
    signed char splitKeys, hidden;
    signed char cull;
    unsigned char unknown11[3];
    signed char variant;
    unsigned char unknown15;
    signed char strip;
    char name[16], texture[32];
    unsigned char unknown47;
    unsigned keys;
};

struct GraphicsBuffer { unsigned __stdcall Release(); };

struct ModelGroup {
    int indexCount, vertexCount;
    int materialCount, bufferCount;
    unsigned variants;
    void *primary, *secondary, *indices;
    GraphicsBuffer *buffers[30];
    struct Texture *textures[3][30];
    ModelMaterial materials[30];

    void bind(void *device);
    void draw(void *device, int level, int cull, int texture);
    void drawMaterial(void *device, int index, int cull, int texture);
};

struct ModelBlend {
    int from, to;
    float weight;
};

struct MotionKey {
    short x, y, z, w;
};

struct BoneDescription {
    char name[32], parentName[32];
    ApiMatrix inverseBind;
    ApiMatrix bind;
    ApiVector3 externalPosition;
    signed char parent, firstChild, nextSibling;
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
    signed char poolIndex;
    signed char unknown55, queryPending, visible, queryStarted, showAxes;
    signed char drawEnabled, unknown5b[3];
    signed char specialPose;
    signed char meshReady, lit, meshPhase, groupPhase, vertexPhase;
    signed char useDetail, detailOverride, detail;
    signed char groupCount;
    signed char fullShader, unknown69[3];
    ApiVector3 minimum, maximum;
    float floorHeight;
    ModelGroup *groups;
    const char *path;
    signed char blendMode, depthPass, outsideHostView;
    signed char clothEnabled;
    signed char attachmentCount;
    unsigned char unknown95[3];
    struct ModelAttachment *attachments[30];
    ModelBlend blends[30];
    Texture *textures[32];
    signed char textureCount;
    char textureFolders[3][16];
    signed char textureSet;
    signed char paletteCount;
    signed char paletteBase;
    unsigned char unknown32c[4];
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

    Model();
    ~Model();
    int open(void *graphicsDevice, const char *filename);
    int loadMotion(const char *filename, int option);
    int releaseAttachments();
    int releaseBuffers();
    int close();
    int closeMotion();
    int initRenderer();
    int initShaders();
    int loadMesh(const unsigned char *data);
    void setTextureFolder(const char *path, int index);
    void setCloth(int enabled);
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
    void rotateJoint(float x, float y, float z, int joint);

    void drawJointAxes();
    void queryBounds(const ApiVector3 *minimum, const ApiVector3 *maximum, int index);
    void beginQuery();
    int queryResult();
    void updateDetail();
    void setTextureSet(int set);
    void enableDetail(signed char enabled);
    void forceDetail(signed char level);
    void drawShadowVolume();
    void drawCamouflaged();
    void drawMesh();
    void uploadPalette();
    void updateGuestCloth();
    void drawAttachments();
    void setBlendMode(signed char mode);
    void updateAttachments();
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
    int detailParts[2], unknown28, unknown2c, unknown30, unknown34;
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

Model *acquireModel();
void releaseModel(Model *model);
void copyModelParts(Model *out, const Model *source);

enum LegacyMeshMode { LegacyNormals, LegacyColors, LegacyHighlight };

struct LegacyMaterial {
    int firstTriangle, triangleCount, firstVertex, vertexCount;
    int textureIndex;
    char textureName[32];
    unsigned color;
    Vec4 diffuse, ambient, specular, emissive;
    float power;
};

struct LegacyModel {
    void *device;
    int shared, unknown08;
    const char *path;
    unsigned char unknown10[12];
    GraphicsBuffer *vertices;
    void *indices;
    Texture *textures[16];
    int unknown64, vertexCount, indexCount, textureCount;
    int unknown74, unknown78;
    LegacyMaterial materials[16];
    int materialCount, mode, stride, format;
    int slot, ownsBuffers;

    LegacyModel();
    ~LegacyModel();
    int open(void *device, const char *name, int mode);
    int loadMesh(const unsigned char *data);
    int releaseBuffers();
    int close(int mode);
    void setupColors();
    void setupLighting();
    void setupHighlight();
    void draw();
    void drawMaterial(int index);
};

extern LegacyModel legacyItems[72], legacyEquipment[36], stageProps[90];
LegacyModel *acquireLegacyInstance();
void drawLegacyItem(int id);
int legacyFileIndex(const LegacyModel *model);
int loadStageProps(int stage);
void releaseStageProps();

void releaseLegacyInstance(LegacyModel *mesh);
