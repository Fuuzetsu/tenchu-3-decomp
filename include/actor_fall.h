#pragma once

#include "stage.h"

extern ActorFrameEvent landingEvents[], longFallEvents[], wallKickEvents[];

void updateFallAttachment(Actor *actor);
Actor *tryAirStealthAttack(Actor *actor);
int tryWallKick(Actor *actor);
int prepareWallKick(Actor *actor);
int wallTargetInRange(Actor *actor, Actor *target, float *distance, float limit);
Actor *checkWallTarget(Actor *actor, Actor *target, float heading);
Actor *findWallTarget(Actor *actor, float heading);
int isVersusStage();
void wallKickAction(Actor *actor);
int clearFallCeiling(Actor *actor, float distance);
void advanceFall(Actor *actor);
void delayFall(Actor *actor);
void stepFallAction(Actor *actor);
void playerFallAction(Actor *actor);
void enemyFallAction(Actor *actor);

int proneTargetAhead(Actor *actor);
int tryProneAttack(Actor *actor);
int tryJumpAttack(Actor *actor);
