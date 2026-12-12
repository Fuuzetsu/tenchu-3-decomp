#pragma once

#include "render.h"

extern Texture *captureTexture, *historyTexture;
extern Surface *captureSurface, *historySurface, *backBuffer, *depthSurface;
extern int blendHistory, pendingScale;
extern float captureWidth, captureHeight;
extern unsigned char historyAlpha;

void initScreenCapture();
void captureScreen();
void setCaptureSize(float width, float height);
void applyBufferScale();
void bindScreenCapture();
void enableHistory(unsigned char alpha);
void disableHistory();
void drawHistory();
