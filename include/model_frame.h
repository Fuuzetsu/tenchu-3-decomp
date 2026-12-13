#pragma once

#include "model_draw.h"
#include "model.h"
#include "view.h"

struct StagePart {
    int firstIndex, indexCount, firstVertex, vertexCount;
    int texture;
    char name[32];
    int alphaCutout;
    ApiVector3 minimum, maximum;
};

struct StageMesh {
    void *device;
    int loaded, drawn;
    char name[128], textureGroup[256], animatedTexture[32];
    unsigned char unknown1ac[12];
    unsigned uploaded, currentGroup;
    int visible, culled;
    GraphicsBuffer *vertices[6];
    void *indices[6];
    // Each group starts 300 entries after the previous group. The last
    // group in ST06/st06_a09_a10 uses 425 of the remaining entries.
    enum { GroupStride = 300 };
    Texture *textures[6 * GroupStride];
    unsigned char formats[6 * GroupStride];
    unsigned lastGroup;
    unsigned vertexCount[6], indexCount[6], textureCount[6];
    unsigned char unknown256c[0x1c];
    StagePart parts[6 * GroupStride];
    unsigned partCount[6];

    StageMesh();
    ~StageMesh();
    void setName(const char *name);
    int open(void *device, const char *filename);
    int close();
    int upload(const unsigned char *data);
    void draw();
    void drawDeferred(unsigned group, unsigned part);
};

// Keep the group stride in bytes as in the original address calculations.
#define STAGE_PARTS(group) ((StagePart *)((char *)parts + (group) * (GroupStride * sizeof(StagePart))))
#define STAGE_TEXTURES(group) ((Texture **)((char *)textures + (group) * (GroupStride * sizeof(Texture *))))
#define STAGE_FORMATS(group) (formats + (group) * GroupStride)

extern struct ArchiveIndex stageArchive;
int loadStageGeometry(const char *filename, StageMesh *mesh);
int releaseStageGeometry(StageMesh *mesh);

struct StageDrawNode : ModelDrawNode {
    Matrix4 transform;
    Vec4 position, angles, offset;
    unsigned char unknown80[0x680];
    int unknown700, unknown704, unknown708, unknown70c, unknown710;
    unsigned char unknown714[0x19e00];
    StageMesh *mesh;
};

struct DeferredStageDraws {
    StageMesh *meshes[10];
    unsigned groups[10], parts[10];
    unsigned count;

    void reset();
    void enqueue(StageMesh *mesh, unsigned group, unsigned part);
    void draw();
};

extern DeferredStageDraws deferredStage;
extern unsigned short modelDrawFlags, previousModelId;
extern Camera *drawCamera;
extern int modelBufferIndex;
extern int modelHighlight, highlightLevel;
extern ModelLighting *remoteEffectModels[32];
extern int remoteEffectIds[32], remoteEffectCount;

void initStageDraw(StageDrawNode *node, StageMesh *mesh, int alternate);
void drawStageMesh(ModelDrawNode *node, int mode);
void drawModelAxes(ModelLighting *model, int mode);
void setModelHighlight(int level, int red, int green, int blue, int alpha);
void queueRemoteEffect(ModelLighting *model, int id);
void drawRemoteEffects();
void drawStencilShade(void *device, unsigned color);
void renderLegacyModel(ModelLighting *model, int mode);
void renderActorModel(ModelLighting *model, int mode);
void drawModelFrame();
void drawActorMesh(ModelLighting *model, int mode, int option);
