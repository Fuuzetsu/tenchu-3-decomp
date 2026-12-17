#pragma once

#include "enemy.h"

enum CivilianFlags {
    CivilianAlarmed = 0x8000,
    ChangingMovement = 0x20000,
    CivilianTransition = InhibitPatrolAction | ChangingMovement
};

int tryEnemyWalk(Actor *actor);
int tryDirectionalJump(Actor *actor);
int tryNpc00Alarm(Actor *actor);
int tryNpc00Movement(Actor *actor);
int tryNpc00Patrol(Actor *actor);
int tryNpc00Escape(Actor *actor);
int tryCivilianGesture(Actor *actor);
int tryCivilianRecovery(Actor *actor);
int tryCivilianMovement(Actor *actor);
int tryEscapeMovement(Actor *actor);
int tryCivilianPatrol(Actor *actor);
int tryCivilianEscape(Actor *actor);
void stopCivilian(Actor *actor);
void backAwayCivilian(Actor *actor);

extern Vec4 civilianRoute[8];
unsigned followCivilianRoute(Actor *actor);

void turnNpc00Left(Actor *actor);
void turnNpc00Right(Actor *actor);
void turnCivilianLeft(Actor *actor);
void turnCivilianRight(Actor *actor);
void walkNpc00(Actor *actor);
void runNpc00(Actor *actor);
void walkCivilian(Actor *actor);
void runCivilian(Actor *actor);
void idleNpc00(Actor *actor);
void alarmedNpc00(Actor *actor);
void idleCivilian(Actor *actor);
void alarmedCivilian(Actor *actor);

unsigned wanderCivilian(Actor *actor);
unsigned startCivilianSearch(Actor *actor);
unsigned watchCivilianTarget(Actor *actor);
unsigned searchCivilianArea(Actor *actor);
unsigned checkCivilianThreat(Actor *actor);
unsigned fleeCivilianTarget(Actor *actor);
