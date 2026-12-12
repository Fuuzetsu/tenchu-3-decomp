#pragma once

#include "model.h"

struct ModelLights {
    Vec4 ambient;
    Vec4 colors[4];
    ApiVector4 positions[4];
    float unknown90, unknown94, radiusScale;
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
