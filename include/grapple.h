#pragma once

#include "item_actions.h"

enum GrappleStatus { GrappleFlying, GrappleFailed, GrappleAttached };

int grappleInRange(WorldItem *item, const Vec4 *point, float range);
int traceGrapple(WorldItem *item, GrappleTarget *target, Vec4 *offset);
int checkGrapplePath(WorldItem *item, GrappleTarget *target, const Vec4 *start);
int aimGrapple(WorldItem *item, GrappleTarget *target);
int grappleAttached(WorldItem *item);
int grappleMissed(WorldItem *item);
int grappleStatus(WorldItem *item);
int cancelGrapple(WorldItem *item);
void fireGrapple(WorldItem *item, const Vec4 *start, const Vec4 *target, float speed,
                 unsigned surface, int skipFlight);
void initGrappleCurve(WorldItem *hook);
void offsetGrappleHead(WorldItem *item, WorldItem *hook);
void offsetGrapplePoint(WorldItem *item, WorldItem *hook, Vec4 *point, int frame,
                        float *step, float *side, float *fall, float *sag);
void rippleGrapplePoint(WorldItem *item, WorldItem *hook, Vec4 *point, int frame);
void drawCurvedGrapple(WorldItem *item, WorldItem *hook);
void drawTightGrapple(WorldItem *item, WorldItem *hook);
void drawLooseGrapple(WorldItem *item, WorldItem *hook);
void moveGrapple(void *data);
void settleGrapple(void *data);
void holdGrapple(void *data);
void waitForGrappleEnd(void *data);
void redrawGrapple(void *data);
