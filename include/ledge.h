#pragma once

#include "stage.h"

struct LedgeCell {
    float x, z, top, bottom;
    int sides;
};

enum LedgeResult { NoLedge, LedgeFound, LedgeObstructed };

void setActorSurface(Actor *actor, unsigned flags);
float ledgeHeightOffset(Actor *actor);
void turnAlongLedge(Actor *actor);
int ledgeCell(Vec4 *position, LedgeCell *cell, float height);
int checkLedgeX(Actor *actor, Vec4 *position, float delta);
int checkLedgeZ(Actor *actor, Vec4 *position, float delta);
int findTerrainLedge(Actor *actor, Vec4 *delta);
int ledgeBlocked(Actor *actor, Vec4 *point, float heading);
int checkLedgeWall(Actor *actor, CollisionResult *result, short useNormal);
int checkLedgeTriangle(Actor *actor, CollisionResult *result, short useNormal);
int traceActorSurface(Actor *actor, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags);
int tryGrabLedge(Actor *actor, Vec4 *offset);

int canClimbLedge(Actor *actor);
void checkAirborneGrab(Actor *actor);
int maintainLedgeGrip(Actor *actor);
int moveAlongLedge(Actor *actor, const Vec4 *start);

void copyXYZ(Vec4 *out, const Vec4 *in);
void beginLedgeAlignment(Actor *actor);
void alignWithLedge(Actor *actor);
void dropLedgeAction(Actor *actor);
void hangLedgeAction(Actor *actor);
