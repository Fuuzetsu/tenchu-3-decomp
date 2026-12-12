#pragma once

#include "model_draw.h"
#include "view.h"

struct StageMesh {
    int unknown00, loaded;
    void draw();
    void drawDeferred(unsigned group, unsigned part);
};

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

void initStageDraw(StageDrawNode *node, StageMesh *mesh);
void drawStageMesh(ModelDrawNode *node, int mode);
void drawModelAxes(ModelLighting *model, int mode);
void setModelHighlight(int level, int red, int green, int blue, int alpha);
void queueRemoteEffect(ModelLighting *model, int id);
void drawStencilShade(void *device, unsigned color);
void renderLegacyModel(ModelLighting *model, int mode);
void renderActorModel(ModelLighting *model, int mode);
void drawModelFrame();
void drawActorMesh(ModelLighting *model, int mode, int option);
