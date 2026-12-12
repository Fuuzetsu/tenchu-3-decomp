#pragma once

#include "model.h"

struct ModelLights {
    Vec4 ambient;
    Vec4 colors[4];
    ApiVector4 positions[4];
    float lightScale, specular, radiusScale;
    int nearest[4];
};

extern ModelLights actorLights, legacyLights;
extern int modelFade;
void saveModelStates(void *device);
void restoreModelStates(void *device);
void setActorLights(const ModelLights *lights);
void setLegacyLights(const ModelLights *lights);
void clearModelFade();
void setModelFade(int fade);
void setModelViewport(int view);
extern unsigned distantShader, actorShader, shadowShader, keyBlendShader, camouflageShader, poseShader;
extern unsigned legacyShader, highlightShader, vertexColorShader;
extern Vec4 shadowDirection;
extern int areaLightCount;
void transformModelLights(ModelLights *settings, const ApiMatrix *world);
void setShadowDirection(const ModelLights *settings, const ApiMatrix *world);
void uploadLegacyLights(void *device, const ModelLights *settings, const ApiMatrix *world);
