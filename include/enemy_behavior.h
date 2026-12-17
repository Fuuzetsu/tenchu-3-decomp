#pragma once

#include "enemy.h"

enum EnemyHistory {
    SawAlertOne = 1, SearchedArea = 2, WatchedTarget = 4, EnteredCombat = 8
};

enum EnemyResponseFlags {
    AlertStance = 0x8000, MovementChanging = 0x20000,
    ReturnToPoint = 0x200000
};

typedef unsigned (*EnemyResponse)(Actor *);

struct EnemyResponses {
    EnemyResponse patrol, startSearch, watchTarget;
    EnemyResponse searchArea, assessThreat, combat;
};

extern EnemyResponses enemyResponses[77];
unsigned chooseEnemyInput(Actor *actor);
int selectAlertScript(Actor *actor);
int canRequestAction94(Actor *actor);
void updateEnemyInput(Actor *actor);
void advanceEnemy(Actor *actor);
void holdEnemy(Actor *actor);
void chooseEnemyClashInput(Actor *actor);

unsigned returnToRoutePoint(Actor *actor);
unsigned investigateFallen(Actor *actor);
unsigned investigateObject(Actor *actor);
unsigned followEnemyTarget(Actor *actor);
unsigned reactToItemEffect(Actor *actor);
unsigned reactToLight(Actor *actor);

void clearEnemyModelEffect(Actor *actor);
void cancelKimTo(Actor *actor);
void releaseEnemyControlLock(Actor *actor);
void cancelGatotuAttack(Actor *actor);
void cancelPoisonAttack(Actor *actor);
void cancelSikiAttack(Actor *actor);
void clearPairedCaptureTrails(Actor *actor);
void clearCaptureTrail(Actor *actor);

void switchEnemyBehavior(Actor *actor, int type, int behavior);
int turnToFaceTarget(Actor *actor, float limit);
