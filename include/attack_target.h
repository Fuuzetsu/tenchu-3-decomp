#pragma once

#include "stage.h"

int contactTargetAngle(Actor *actor, CollisionBody *target, float *angle);
void retainAttackTarget(Actor *actor, CollisionBody *other);
void checkAttackContact(Actor *actor);

CollisionBody *scanAttackTargets(Actor *actor, CollisionBody **bodies, int count);
CollisionBody *findAttackTarget(Actor *actor);
void turnAttackPositive(Actor *actor);
void turnAttackNegative(Actor *actor);
void aimPlayerAttack(Actor *actor);
void turnTowardStick(Actor *actor, float limit);
