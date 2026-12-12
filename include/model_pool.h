#pragma once

#include "model.h"

struct ClothVertex {
    float x, y, z;
    unsigned color;
    float u, v;
};

struct AttachmentVertex {
    ApiVector3 position, velocity;
    float restLength[6];
    short neighbors[6];
    signed char pinned;
    unsigned char unknown3d[3];
};

struct ModelAttachment {
    ClothVertex mesh[128];
    AttachmentVertex vertices[128];
    unsigned short indices[768];
    int vertexCount, indexCount;
    float unknown3208, unknown320c;
    int paletteSlot;
    unsigned char unknown3214[8];
    float unknown321c;
    signed char grid, pinCount, columns, rows;
    float widthStep, heightStep;
    void *device;
    ApiVector3 start, end;
    unsigned char unknown3248[8];
    ApiMatrix transform;
    unsigned char unknown3290[4];
    Model *owner;
    unsigned char unknown3298[0x28];

    ModelAttachment();
    ~ModelAttachment();
    void makeGrid(int cols, int rows, float dx, float dy);
    void init(void *graphicsDevice);
    void buildLinks();
    void addWind(const ApiVector3 &wind);
    int load(void *device, const unsigned char *data);
};

extern ModelAttachment activeCloth[2];
void clearActiveAttachments();
int makeClothIndices(unsigned short *out, int rows, int columns);

struct ModelPool {
    Model instances[80];
    BoneDescription skeletons[20][35];
    ModelGroup groups[20][5];
    ModelAttachment attachments[80];

    ModelPool();
    ~ModelPool();
    Model *acquire();
    void release(Model *model);
    BoneDescription *acquireSkeleton();
    void releaseSkeleton(BoneDescription *skeleton);
    ModelGroup *acquireGroups();
    void releaseGroups(ModelGroup *group);
    ModelAttachment *acquireAttachment();
    void releaseAttachment(ModelAttachment *part);
};

extern ModelPool modelPool;
