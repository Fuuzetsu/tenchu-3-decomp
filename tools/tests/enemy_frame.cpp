#include "enemy.h"
#include "enemy_playback.h"
#include "model_motion.h"
#include "model_draw.h"
#include "screen.h"
#include "scene_actor.h"
#include <cassert>

static_assert(sizeof(EnemyFrame) == 22);
int jointPlayback;
unsigned demoFlags, missionFlags, heldButtons[2], recentButtons[2], pressedButtons[2];
float healthBeforeChange[2], healthAfterChange[2];
static Actor *victim;
static int attachmentId, animation, blend, shared, effect, actorFrames, contacts, moves;
static int voices, healthDisplays, side, healthFlags;
extern int terrainSamples;

Actor *jointTarget() { return victim; }
int legacyFileIndex(const LegacyModel *) { return attachmentId; }
void playActorAnimation(Actor *, int id, int duration) { animation = id; blend = duration; }
void playSharedAnimation(Actor *, int id, int duration) { shared = id; blend = duration; }
void queueRemoteEffect(ModelLighting *, int id) { effect = id; }
void updateActorAnimation(Actor *) { ++actorFrames; }
int readActorInput(Actor *, int) { return 0; }
void resolveActorContacts(Actor *) { ++contacts; }
void moveOnTerrain(Actor *) { ++moves; }
int checkActorDamage(Actor *) { return 0; }
int checkActorEffect(Actor *) { return 0; }
int checkItemContact(Actor *) { return 0; }
Task *spawnChangeEffect(const Vec4 *, int) { return nullptr; }
int setActorAppearance(ModelLighting *, int) { return 0; }
void playActorVoice(Actor *, int) { ++voices; }
int deathSlotActive(Actor *) { return 0; }
void unregisterPlayer(int) {}
void addPlayerCameraFlags(short, unsigned short) {}
Task *createDeathAura(ModelLighting *) { return 0; }
void queueHealthDisplay(int player, Actor *, int, unsigned flags)
{
    ++healthDisplays;
    side = player;
    healthFlags = flags;
}

static void checkPlayback(ActorType *type)
{
    Actor actors[PlaybackActors] = {};
    ActorAttachment prop = {};
    ActorAnimation clips[PlaybackActors] = {};
    // The legacy cache lookup uses only a non-null token in this test.
    prop.lighting.legacy = reinterpret_cast<LegacyModel *>(&prop);
    stageActors.count = PlaybackActors;
    for (int i = 0; i < PlaybackActors; ++i) {
        stageActors.actors[i] = &actors[i];
        actors[i].type = type;
        actors[i].actorIndex = i;
        actors[i].animations = clips + i;
        actors[i].attachment = &prop;
        actors[i].lighting.rotation = {-0.75f, 0.5f, 0, 1};
        actors[i].health = 45.9f;
        actors[i].previousHealth = 50.6f;
    }
    attachmentId = 23;
    for (int f = 0; f < PlaybackFrames; ++f) {
        recordingFrame = f;
        for (int i = 0; i < PlaybackActors; ++i) {
            actors[i].lighting.position = {i + 0.25f, -f - 0.75f, float(1000 - f - i), 1};
            actors[i].lighting.motionFlags = i & 1;
            actorAnimationChanges[i] = {(unsigned char)f, -1, 4, 0, 0};
        }
        recordEnemyFrames();
        for (int i = 0; i < PlaybackActors; ++i) {
            auto &change = actorAnimationChanges[i];
            assert(change.animation == 255 && change.source == 4 && !change.actorIndex);
        }
    }
    for (int f = PlaybackFrames - 1; f >= 0; --f) {
        playbackFrame = f;
        for (int i = 0; i < PlaybackActors; ++i) {
            Actor remote = {};
            playEnemyFrame(&remote, i);
            auto &model = remote.lighting;
            assert(model.position.x == i && model.position.y == -f && model.position.z == 1000 - f - i);
            assert(remote.position.x == model.position.z && !remote.position.y && !remote.position.z);
            assert(model.rotation.x == -0.75f && model.rotation.y == 0.5f && model.motionFlags == unsigned(i & 1));
            assert(remote.health == 45 && remote.previousHealth == 50 && animation == f && blend == -1);
        }
    }
    victim = &actors[3];
    jointPlayback = 1;
    playbackFrame = recordingFrame = 25;
    attachmentId = 88;
    victim->lighting.renderFlags = 0x100000;
    actorAnimationChanges[3] = {9, 4, 2, 5, 0};
    recordEnemyFrames();
    assert(enemyFrames[4][25].change.animation == 25);
    assert((unsigned short)enemyFrames[3][25].attachment == (0x8000 | 88));
    runRemoteEnemy(victim);
    assert(effect == 88 && victim->sharedAnimations == clips + 5 && shared == 9 && blend == 4);
    assert(victim->position.x == 3 && victim->position.y == -199 && victim->position.z == 798);
    assert(victim->rotation.y == 0.5f && actorFrames == 1);
    attachmentId = 23;
    recordEnemyFrames();
    assert(enemyFrames[3][25].attachment == 23);
    victim->attachment = nullptr;
    recordEnemyFrames();
    assert(enemyFrames[3][25].attachment == 23);
    victim->attachment = &prop;
    prop.lighting.legacy = nullptr;
    recordEnemyFrames();
    assert(!enemyFrames[3][25].attachment);
    jointPlayback = 0;
    victim = nullptr;
    stageActors = {};
}

static void checkActorBounds(ActorType *type)
{
    Actor actor = {};
    actor.type = type;
    actor.lighting.worldMin = {-70, -100, -40};
    actor.lighting.worldMax = {70, 12, 40};
    actor.lighting.position.y = 10;
    actor.stateFlags = 0x80;
    updateActorPosition(&actor);
    assert(actor.height == -110 && actor.radius == 70);
    actor.lighting.worldMax.x = 400;
    updateActorPosition(&actor);
    assert(actor.radius == 85);
    actor.action = 20;
    updateActorPosition(&actor);
    assert(actor.radius == 50);
    actor.stateFlags = 4;
    updateActorPosition(&actor);
    assert(actor.height == -152 && actor.radius > 29 && actor.radius < 31);
    actor.flags = AnchorsSet;
    actor.anchorA = {0, 50, 10};
    actor.anchorB = {10, 500, 15};
    type->appearance = 55;
    updateActorPosition(&actor);
    assert(actor.stagePosition.x == 10 && actor.stagePosition.y == -140 && actor.stagePosition.z == 20);
    assert(actor.height == -152);
    type->appearance = 69;
}

static void checkFalling(ActorType *type)
{
    Actor actor = {};
    ActorAttachment attachment = {}, other = {};
    actor.type = type;
    actor.playerIndex = 2;
    actor.attachment = &attachment;
    actor.health = 45;
    attachment.children[1] = &other;
    attachment.lighting.highlighted = other.lighting.highlighted = 1;
    stageActors.activeEnemies = 1;
    assert(!checkStageResponse(&actor) && !updateFallingActor(&actor));
    stageActorResponse = [](Actor *, Vec4 *out, float *heading) {
        *out = {5, 10, 15, 1};
        *heading = 0.5f;
        return 0x80000000u;
    };
    assert(!checkStageResponse(&actor) && actor.position.y == 10 && actor.lighting.rotation.y == 0.5f);
    stageActorResponse = nullptr;
    stageFallZone = [](const Vec4 *, int layer) { return layer + 1; };
    assert(checkStageResponse(&actor) && actor.viewHeight == 10 && (actor.flags & ActorDetached));
    actor.stagePosition.y = 810;
    assert(updateFallingActor(&actor) && actor.health == 45 && !actor.requests);
    actor.stagePosition.y = 811;
    assert(updateFallingActor(&actor) && !actor.health && actor.previousHealth == 45 && actor.requests == 1);
    assert(actor.alertState == 16 && !stageActors.activeEnemies && stageActors.defeatedEnemies == 1);
    assert(!attachment.lighting.highlighted && !other.lighting.highlighted);
    assert(healthDisplays == 1 && side == 2 && !healthFlags);
    stageFallZone = nullptr;
    stageActors = {};
}

static void checkAttention(ActorType *type)
{
    Actor actor = {}, target = {};
    actor.type = type;
    actor.enemyTarget = &target;
    target.position = {-500, 0, -100, 1};
    assert(!facingTarget(&actor, 1.0f) && facingTarget(&actor, 1.5f));
    actor.alertState = 8;
    actor.combatFlags = TargetVisible;
    aimAtTarget(&actor, &target.position);
    assert(actor.lighting.lookYaw < -0.069f && actor.lighting.lookYaw > -0.07f);
    rememberEnemyTarget(&actor);
    assert(actor.routeTarget.x == -500 && (actor.combatFlags & 0x100));
    actor.alertState = 0;
    actor.combatFlags = 0;
    Vec4 point = {3, 5000, 4, 1};
    recordNoise(&point, 25);
    assert(checkEnemyNoise(&actor) && actor.alertState == 2 && actor.routeTarget.x == 3);
    assert((actor.enemyFlags & RestartAtNearest) && !actor.behaviorTimer);
    assert(checkEnemyNoise(&actor) && actor.behaviorTimer == 480);
    gameFlags = Timing50Hz;
    assert(checkEnemyNoise(&actor) && actor.behaviorTimer == 400);
    actor.commandId = 14;
    actor.animation = 196;
    assert(checkEnemyNoise(&actor) && actor.behaviorPhase == 200);
    gameFlags = 0;
    stageActors = {};
}

static int actionOrder;
static void checkLocalUpdate(ActorType *type)
{
    Actor actor = {}, player = {};
    actor.type = type;
    actor.playerIndex = 2;
    actor.actorIndex = 2;
    actor.enemyTarget = playerActors[0] = &player;
    actor.behavior = [](Actor *a) { a->queuedInput = 0x100 | 2; };
    actor.preAction = [](Actor *) { actionOrder = 1; };
    actor.postAction = [](Actor *) { assert(actionOrder == 12); actionOrder = 123; };
    actor.updateAction = type->actions[58] = [](Actor *) { assert(actionOrder == 1); actionOrder = 12; };
    actor.pressedButtons = ButtonB;
    actor.lighting.worldMin.y = -120;
    renderFrame = 14;
    terrainSamples = 0;
    player.lighting.position.z = -100;
    actor.type->sightRange = 1000;
    actor.type->horizontalFov = actor.type->verticalFov = 0.8f;
    runEnemy(&actor);
    assert(actionOrder == 123 && actor.action == 58 && actor.buttonBWindow == 6 && actor.buttonBDelay == 26);
    // Eye at y = -108, target 100 units ahead. A 147-unit segment
    // visits the starting cell and eight additional 20-unit samples.
    assert(actorFrames == 2 && contacts == 1 && moves == 1 && terrainSamples == 9 && (actor.combatFlags & TargetVisible));
    player.position.z = 2000;
    ++renderFrame;
    runEnemy(&actor);
    assert(contacts == 1 && moves == 2 && terrainSamples == 9 && actor.playerDistance[1] == 2000);
    demoFlags = 1;
    runEnemy(&actor);
    assert(actorFrames == 3 && moves == 2);
    demoFlags = 0;
    missionFlags = 1;
    runEnemy(&actor);
    assert(actorFrames == 3 && !(actor.combatFlags & TargetVisible));
    missionFlags = 0;
    playerActors[0] = nullptr;
    type->actions[58] = idleActor;
}

void checkEnemyFrames()
{
    stageActors = {};
    ActorType *type = actorTypes[0];
    checkPlayback(type);
    checkActorBounds(type);
    checkAttention(type);
    checkFalling(type);
    checkLocalUpdate(type);
}
