#pragma once

#include "enemy_data.h"
#include "stage.h"

struct EnemyMaster : Task {
    short phase, frame;
};

extern short stageEnemyCounts[3][3][10], extraEnemyCounts[3][3][2], otherEnemyCounts[19];
extern int enemyShutdown, enemyMode;
extern Actor *pendingDefeatSource;
extern char debugText[256];

void initEnemies();
void stopEnemies();
void updateEnemyMaster(void *task);
void updateEnemy(void *task);
void runEnemy(void *task);
void drawEnemy(void *task);
void releaseEnemy(void *task);
void destroyEnemy(Actor *actor);
int removeEnemy(Actor *actor);
int spawnPlacedEnemy(int index);
int spawnEnemy(int type, unsigned short id, float heading, const Vec4 *position);
short rollFunds(int item);
void giveActorFunds(Actor *actor, int item);
void unregisterFallenActor(Actor *actor);

extern Actor *fallenActors[64], *nearbyFallen[64];
extern float fallenDistance[64];
extern int fallenCount;
int registerFallenActor(Actor *actor);
void resetFallenActors();
int findFallenActors(Actor ***actors, float **distances, Actor *center, float radiusSquared);

extern ActorAction enemyExitActions[];
int enemyInRange(Actor *actor, float limit, int includeAlert);
int updateEnemyArea(Actor *actor);

enum ScriptFlags {
    TurnPositive = 1,
    CommandStarted = 0x80000000
};
enum EnemyCombatFlags {
    RestoreRegistration = 0x2000, OutsideActiveArea = 0x4000,
    InhibitPatrolAction = 0x10000, HasPatrol = 0x40000, RecoverMovement = 0x80000,
    FoundFallen = 0x400000, FoundObject = 0x800000, ForceInactiveArea = 0x10000000
};
enum EnemyFlags { RestartAtNearest = 0x400 };
int turnInput(Actor *actor, float heading);
void startEnemyCommand(Actor *actor);
unsigned playEnemyScript(Actor *actor);
float floorHeightAhead(Actor *actor, float distance);
int checkEnemyTarget(Actor *actor);
short itemEffectActive();
int checkEnemyLight(Actor *actor);
void turnTowardTarget(Actor *actor);
int findNearbyObject(Vec4 *out, Actor *actor);
int findNearbyFallen(Vec4 *out, Actor *actor);

void startEnemyEffects(Actor *actor);
void waitForMission(void *task);
void runRemoteEnemy(void *task);
void drawRemoteEnemy(void *task);
void idleActor(Actor *actor);
int enemyAreaLayer(const Vec4 *position, int layer);
void measureLocalAnchor(Actor *actor);
int addCollectedFunds(Actor *actor, int amount);
void clearCollectedFunds(Actor *actor);
extern unsigned char *enemyPatterns[];
void initActorInput(ActorInputHistory *history, unsigned char **patterns);
extern int (*selectEnemyLayer)(const Vec4 *position, int layer);
int stage2EnemyLayer(const Vec4 *position, int layer);
int stage9EnemyLayer(const Vec4 *position, int layer);
