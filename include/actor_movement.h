#pragma once

#include "stage.h"

void subtractXZ(Vec4 *out, const Vec4 *a, const Vec4 *b);
void applyMovementCarry(Actor *actor);
void moveSingleActor(Actor *actor);
int movePairedActor(Actor *actor);
int clipPairPath(Actor *actor, Vec4 *point, const Vec4 *delta);
void resolvePairMotion(Actor *actor);
int unsafeFooting(const Vec4 *point);
int resolveCarefulStep(Actor *actor);
int moveOnCeiling(Actor *actor);
int tryWallCling(Actor *actor, int checkAngle, float heading);
int beginWallCling(Actor *actor, int checkAngle, float heading);
int moveOnWall(Actor *actor);
int followWall(Actor *actor);
void alignActorToBody(Actor *actor);
