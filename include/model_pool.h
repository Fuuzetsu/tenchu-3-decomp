#pragma once

#include "model.h"

struct ClothVertex {
    float x, y, z;
    unsigned color;
    float u, v;
};

struct AttachmentVertex {
    // Pinned vertices keep the original local position in the velocity slot.
    ApiVector3 velocityOrPin, normal;
    float restLength[6];
    unsigned short neighbors[6];
    signed char pinned, visited;
    unsigned char unknown3e[2];
};

struct ModelAttachment {
    ClothVertex mesh[128];
    AttachmentVertex vertices[128];
    unsigned short indices[768];
    int vertexCount, indexCount;
    float damping, gravity;
    int paletteSlot;
    float unknown3214, floorY;
    float unknown321c;
    signed char grid, pinCount, columns, rows;
    float widthStep, heightStep;
    void *device;
    ApiVector3 movement, previousAnchor;
    unsigned char unknown3248[8];
    ApiMatrix transform;
    signed char softPins, viewCount, rightView;
    unsigned char unknown3293;
    Model *owner;
    Texture *stageTexture;
    char stageTextureName[32];
    unsigned char unknown32bc[4];

    ModelAttachment();
    ~ModelAttachment();
    void makeGrid(int cols, int rows, float dx, float dy);
    void init(void *graphicsDevice);
    void buildLinks();
    void step();
    void integrate();
    void applyTension();
    void constrainGrid();
    void updateNormals();
    void setFloor(float height);
    void movePins(const ApiMatrix *palette);
    void shift(const ApiVector3 *translation);
    void moveWorld(const ApiMatrix *world);
    void setCorners(const ApiVector3 *left, const ApiVector3 *right);
    void shade(const Vec4 *ambient, const Vec4 *color0, const ApiVector4 *pos0,
               const Vec4 *color1, const ApiVector4 *pos1, const Vec4 *color2, const ApiVector4 *pos2);
    void drawCapture();
    void flipNormals();
    void draw();
    void addWind(const ApiVector3 &wind);
    int load(void *device, const unsigned char *data);
};

extern ModelAttachment activeCloth[2];
void clearActiveAttachments();
void drawCamouflageCloth();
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
