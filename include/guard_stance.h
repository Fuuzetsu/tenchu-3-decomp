#pragma once

#include "enemy_behavior.h"

struct StanceFrames {
    short hideWeapon, showWeapon, unknown, alert;
};

extern StanceFrames stanceFrames[113];

int tryGuardAttack(Actor *actor);
int tryPatrolGesture(Actor *actor);
int tryAlertGesture(Actor *actor);
int tryPatrolMovement(Actor *actor);
int tryAlertMovement(Actor *actor);
int tryPatrolInput(Actor *actor);
int tryAlertInput(Actor *actor);
int hasWeaponSound(Actor *actor);
int spottingSoundFrame(Actor *actor);
void guardIdleStance(Actor *actor);
void guardAlertStance(Actor *actor);

void guardForwardStrike(Actor *actor);
void guardTurnLeft(Actor *actor);
void guardTurnRight(Actor *actor);
void guardWalk(Actor *actor);
void guardRun(Actor *actor);
void guardBow(Actor *actor);
