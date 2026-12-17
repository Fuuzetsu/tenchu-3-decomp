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
