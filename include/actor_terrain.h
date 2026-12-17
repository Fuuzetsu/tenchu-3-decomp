#pragma once

#include "stage.h"

float actorBaseHeight(Actor *actor);
int aboveTerrain(CollisionBody *body, float *height);
void followHoverGround(Actor *actor);
void followGround(Actor *actor);
void correctClimbHeight(Actor *actor);
int checkActorLanding(Actor *actor);
int tryCeilingCling(Actor *actor);
int handleCeilingHit(Actor *actor);
void checkVerticalMotion(Actor *actor);
int clearActorFloor(Actor *actor, float distance);
int findStealthFloor(Actor *actor, float *height);
float eventFloorHeight(Actor *actor, const Vec4 *point);
