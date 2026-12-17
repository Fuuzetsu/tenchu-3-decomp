#pragma once

#include "stage.h"

int tryDualButtonSkill(Actor *actor);
int tryFeignDeath(Actor *actor);
int tryGrabInput(Actor *actor);
int tryHeldBlock(Actor *actor);
int tryMovementInput(Actor *actor, int locked);
int tryModel43Input(Actor *actor, int locked);
void runIntoLeap(Actor *actor);
void heldBlock(Actor *actor);
void stepEvasion(Actor *actor);
void evadeAction(Actor *actor);
void lockedMovement(Actor *actor);
void chooseGait(Actor *actor);
void freeMovement(Actor *actor);
void movePlayerAction(Actor *actor);
void playerIdle(Actor *actor);
void versusIdle(Actor *actor);

void crouchWalk(Actor *actor);
void crouchIdle(Actor *actor);
void crouchFlip(Actor *actor);
void enemyCrouchIdle(Actor *actor);
void stepCrouch(Actor *actor, int animation, unsigned direction);
void crouchForward(Actor *actor);
void crouchBack(Actor *actor);
void crouchLeft(Actor *actor);
void crouchRight(Actor *actor);

void feignDeath(Actor *actor);
void ceilingCling(Actor *actor);

extern ActorFrameEvent idleShiftEvents[];
int tryStandMovement(Actor *actor);
int tryStandInput(Actor *actor);
void idleRipple24(Actor *actor);
void idleRipple29(Actor *actor);

extern ActorFrameEvent stepForwardEvents[], stepBackEvents[];
extern ActorFrameEvent stepLeftEvents[], stepRightEvents[], sneakTurnEvents[];
int tryStrideInput(Actor *actor);
int tryCrouchStrideInput(Actor *actor);
void directionalRun(Actor *actor);
void stepBackwardTurn(Actor *actor);
void turnBackward(Actor *actor);
void turnCrouchingBack(Actor *actor);
void stepHeldDirection(Actor *actor, int clip, unsigned button, int blend);
void walkBackward(Actor *actor);
void stepDirectionalDodge(Actor *actor, int clip);
void directionalStepForward(Actor *actor);
void directionalStepBack(Actor *actor);
void directionalStepRight(Actor *actor);
void directionalStepLeft(Actor *actor);
