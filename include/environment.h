#pragma once

struct FogColorBytes {
    unsigned char r, g, b, a;
};

extern float fogStart;
extern float fogEnd;
extern float fogScale;
extern float fogRangeSquared;
extern int fogRangeLimit;
extern FogColorBytes fogColor;
extern FogColorBytes savedFogColor;
extern float projectionDepthMax;
extern int stageValue1d8;
extern int stageValue674;

void setFog(float start, float end, int r, int g, int b, int a, float scale);
void setEnvironment(int stage);
