#pragma once

#include "lighting.h"

enum { InDrawList = 0x8000, DrawLayers = 8 };
extern ModelDrawNode drawHead, drawTail;
extern ModelDrawNode layerMarkers[DrawLayers], layerEnds[DrawLayers];
extern Vec4 layerVectors[DrawLayers];
extern int modelDrawRequests, skippedModels;
extern unsigned renderFrame;
extern short lastModelId;
extern Matrix4 modelProjection[2];

void initModelDrawList();
void queueModelNode(ModelDrawNode *node);
void insertModelNode(ModelDrawNode *node, ModelDrawNode *at);
void insertModelMarker(ModelDrawNode *node);
void saveModelProjection();
void setBoundsTransform(const Matrix4 *transform);
void transformBound(Vec4 *out, const Vec4 *in);
void updateModelBounds(ModelLighting *model);
void setModelLights(ModelLighting *model, unsigned short first, unsigned short second,
                     unsigned short third, unsigned short fourth, unsigned short ambient);
void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode);
int drawModel(ModelLighting *model, int mode);
int submitModelNode(ModelDrawNode *node, int mode);
int releaseModelResource(int id);
