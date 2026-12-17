#pragma once

#include "actor_contact.h"
#include "enemy_data.h"
#include "stage.h"

struct EnemyMaster : Task {
    short phase, frame;
};

extern short stageEnemyCounts[3][3][10], extraEnemyCounts[3][3][2], otherEnemyCounts[19];
extern int enemyShutdown, enemyMode;
extern Actor *pendingDefeatSource;
extern char debugText[256];

void initEnemies(int stage);
void stopEnemies(int unused);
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
    TurnOnLoss = 0x80, HasSearchPoint = 0x100, InhibitAutoJump = 0x1000,
    RestrictedGround = 0x100000,
    InLightVolume = 0x200, TrackTarget = 0x400, Hovering = 0x800,
    RestoreRegistration = 0x2000, OutsideActiveArea = 0x4000,
    InhibitPatrolAction = 0x10000, HasPatrol = 0x40000, RecoverMovement = 0x80000,
    FoundFallen = 0x400000, FoundObject = 0x800000, IgnoreTarget = 0x8000000,
    ForceInactiveArea = 0x10000000, ForwardPathBlocked = 0x20000000,
    TargetVisible = 0x80000000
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

void updateActorPosition(Actor *actor);
void aimAtTarget(Actor *actor, const Vec4 *target);
int facingTarget(Actor *actor, float limit);
void rechargeActor(Actor *actor);
void updateButtonB(Actor *actor);
int clearMovement(Actor *actor);
void rememberEnemyTarget(Actor *actor);
int checkStageResponse(Actor *actor);
int checkActorDamage(Actor *actor);
int checkActorEffect(Actor *actor);
int checkItemContact(Actor *actor);
int checkActorItem(Actor *actor);
int inEffectAction(Actor *actor);
int readActorInput(Actor *actor, int player);
int checkEnemyNoise(Actor *actor);
int applyEnemyInput(Actor *actor);
void playEnemyAmbient(Actor *actor);
int updateFallingActor(Actor *actor);
void moveOnTerrain(Actor *actor);
void selectEnemyTarget(Actor *actor);
int canSeeActor(float *distance, Actor *actor, Actor *target, unsigned previous);
void updateEffectAction(Actor *actor);

extern int (*stageFallZone)(const Vec4 *position, int layer);
extern unsigned (*stageActorResponse)(Actor *actor, Vec4 *position, float *heading);
int inFallZone(const Vec4 *position, int layer);
unsigned actorStageEvent(Actor *actor, Vec4 *position, float *heading);
void beginActorFall(Actor *actor);
void displayActorHealth(Actor *actor, Actor *source, int extended, unsigned flags);
void clearAttachmentHighlight(ActorAttachment *attachment);

extern int playerAlert[2];
extern float nearestEnemyDistance[2];
extern Vec4 enemyLightColor;
extern short defeatSounds[];

void reviveEnemy(Actor *actor);
void resetDefeatSource(Actor *actor);
int playDefeatResponse(Actor *actor, int delay);
void recordPlayerAlert();
void playPlayerAlert();

void saveSightOrigin(const Vec4 *position);
void restoreSightOrigin(Vec4 *position);
int canSeeObject(Actor *actor, CollisionBody *object);
int canSeePoint(Actor *actor, const Vec4 *point);
int checkForwardPath(Actor *actor, float distance, Vec4 *hit);
Actor *nearestActiveEnemy(Actor *actor, float radius);
extern unsigned activeEnemyVolumes;

void turnAwayFromTarget(Actor *actor);
int glancingContact(Actor *actor);
int rankNearbyEnemy(Actor *actor);
