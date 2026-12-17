#pragma once

#include "enemy.h"

enum EnemyHistory {
    SawAlertOne = 1, SearchedArea = 2, WatchedTarget = 4, EnteredCombat = 8
};

enum EnemyResponseFlags {
    AlertStance = 0x8000, MovementChanging = 0x20000,
    ReturnToPoint = 0x200000,
    ReactingToLight = 4, ReactingToItem = 16, FollowingTarget = 32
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
int useEnemyItem(Actor *actor);

int fallZoneAhead(Actor *actor, float distance);
int hitPlayerBody(Actor *actor);
void movePointForward(Vec4 *point, float heading, float distance);
void turnTowardTargetAtRate(Actor *actor, float speed);
unsigned targetAttackMask(Actor *actor);
int waitOnRestrictedGround(Actor *actor);
int checkPatrolInterrupts(Actor *actor);
void tryEnemyItemAtRange(Actor *actor);
int holdEnemyPosition(Actor *actor);
int canEngageTarget(Actor *actor);

extern unsigned short spottingDigits[3][3];
void setEnemyAlert(Actor *actor, int level);
int selectSpottingReaction(Actor *actor);

struct TacticWeights {
    short count;
    signed char weights[18];
};

struct RangeTactics {
    TacticWeights contact, near, far;
};

int rollTactic(TacticWeights *table);
int selectRangeTactic(Actor *actor, RangeTactics *tactics, float nearRange, float farRange);
void startEnemyTactic(Actor *actor, int tactic, int frames);
int respondToTargetAim(Actor *actor, float range, short timeout, int options);
unsigned retreatFromTarget(Actor *actor);
unsigned tryLowHealthRetreat(Actor *actor);
int playStanceAnimation(Actor *actor, int alertClip, int idleClip);

unsigned pursueAsGuard(Actor *actor, int allowJump, float range);
unsigned pursueAsBoss(Actor *actor, int allowJump, float range);
