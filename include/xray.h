#pragma once

#include "actor_events.h"

struct XRayLayer {
    float x, y, pivotX, pivotY, dx, dy, halfWidth, halfHeight, scale, angle;
    short timer, phase, unknown2c;
};

struct XRay : Task {
    short type, life;
    XRayLayer background, moving, second, mask;
};

extern float xrayWidth[7], xrayHeight[7], xrayScale[7];
extern int xrayU[7], xrayV[7];
extern float xrayMoveTime, xraySecondTime;

void updateXRay(void *task);
void drawXRay(void *task);
void updateXRayBackground(XRay *effect, XRayLayer *layer);
void updateXRayMoving(XRay *effect, XRayLayer *layer);
void updateXRaySecond(XRay *effect, XRayLayer *layer);
void updateXRayMask(XRay *effect, XRayLayer *layer);
void drawXRayBackground(XRay *effect, XRayLayer *layer);
void drawXRayMoving(XRay *effect, XRayLayer *layer);
void drawXRaySecond(XRay *effect, XRayLayer *layer);
void drawXRayMask(XRay *effect, XRayLayer *layer);
