#pragma once

#include "stage.h"

enum GuardResult { NoGuard, GuardHit, GuardBroken, AttackParried, AlreadyParrying };

int checkPlayerGuard(Actor *actor, CollisionBody *source);
int checkEnemyGuard(Actor *actor, CollisionBody *source);
void deflectAttack(Actor *attacker, Actor *defender);
void guardHitAction(Actor *actor);
void guardBreakAction(Actor *actor);
void parryAction(Actor *actor);
void deflectedAction(Actor *actor);
