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
