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

extern JumpProfile playerJumps[], enemyJumps[];
extern ActorFrameEvent jumpEvents[], ayameJumpEvents[], doubleJumpEvents[], enemyDoubleJumpEvents[];
extern ActorFrameEvent backJumpEvents[], flipEvents[];
int tryLandingInput(Actor *actor);
int prepareWallRebound(Actor *actor);
void advanceJump(Actor *actor);
void advanceWallRebound(Actor *actor);
void wallRebound(Actor *actor);
void stepJump(Actor *actor);
void reverseView(Actor *actor);
void standingJump(Actor *actor);
void runningJump(Actor *actor);
void doubleJump(Actor *actor);
void backJump(Actor *actor);
void flipJump(Actor *actor);
void enemyStandingJump(Actor *actor);
void enemyRunningJump(Actor *actor);
void sideJump(Actor *actor);
void enemyDoubleJump(Actor *actor);
void enemyBackJump(Actor *actor);
void enemyFlipJump(Actor *actor);
