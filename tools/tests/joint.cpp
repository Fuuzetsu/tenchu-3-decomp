// Drive the paired attack and stealth kill tasks frame by frame without the renderer.
#include "scene_actor.h"
#include "stealth.h"
#include "actor_animation.h"
#include "actor_events.h"
#include "character.h"
#include "player_camera.h"
#include "camera_control.h"
#include "save.h"
#include "results.h"
#include "screen.h"
#include <cassert>
#include <cstring>

static JointScene scene;
static StealthEffect solo;
static int award;
static bool floorContact;
unsigned stageSignals;
float healthBeforeChange[2], healthAfterChange[2];
float randomUnit() { return 0.5f; }
void setFrameBlend(unsigned mode, int amount) { assert(mode == 1 && amount == 96); }
void setEnvironment(int) {}
void addStealthGauge(short amount, short player) { assert(player == 0); award += amount; }
int checkBodyContacts(CollisionBody *, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned)
{
    assert(delta->y == 15 && mask == 0x20000);
    hit->count = floorContact;
    hit->normalCount = 0;
    return 1;
}
float terrainHeight(const Vec4 *) { return 100.0f; }
static Actor copies[3], cast[3];
static ActorType type;
static ActorAttachment attachments[3];
static ActorAction actions[100];
static ActorAnimation motions[217];
static PlayerCamera bindings[2];
static int allocated, freed, limit, overlays, effects, shots, events;
static bool online, host, modelEnded, blocked;
short currentStage;
static unsigned traceMask;
void jointPosition(Vec4 *position, ModelLighting *model, int index)
{
    assert(index == 1);
    *position = model->position;
}
int traceStageLine(CollisionBody *, const Vec4 *, CollisionResult *hit, unsigned mask, unsigned)
{
    traceMask = mask;
    hit->count = blocked;
    return 1;
}
static int blends;
static short suspended;

int playerPort[2] = {2, 3};
SaveBuffer gameSave;
unsigned recentButtons[2];
PlayerCamera *playerCameras[2] = {bindings, bindings + 1};
Matrix4 identity;

int onlineSessionActive() { return online; }
void setGameplaySuspension(short value) { suspended = value; }
void startJointEffect(JointScene *active, int mode)
{
    assert(active == &scene && mode == 0);
    ++effects;
}
void drawScreenQuad(int depth, unsigned color, int blend, int option)
{
    assert(depth == 0xffffff && color == 0xff808080 && blend && option);
    ++overlays;
}
void queueHealthDisplay(int mode, Actor *actor, int, unsigned)
{
    assert(mode == 2 && actor == &cast[2]);
}

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (!strcmp(name, "ST_BL")) {
        assert(priority == 20000 && size == sizeof(solo));
        solo = {};
        solo.update = callback;
        return &solo;
    }
    if (!strcmp(name, "JNT_S")) {
        assert(priority == 150 && size == sizeof(scene));
        scene = {};
        scene.update = callback;
        return &scene;
    }
    assert((!strcmp(name, "FAKE") || !strcmp(name, "EFAKE")) && priority == 9100 && size == sizeof(Actor));
    if (allocated >= limit)
        return nullptr;
    Actor *actor = &copies[allocated++];
    *actor = {};
    actor->update = callback;
    return actor;
}
void destroyTask(Task *) { ++freed; }
ActorAttachment *createAttachment(int id, int mode, ModelLighting *, Actor *actor)
{
    assert(id == scene.original[actor - copies]->attachment->id && mode == 5);
    return &attachments[id];
}
void freeAttachment(ActorAttachment *) {}
int loadActorModel(ModelLighting *, int, int) { return 1; }
int drawActorModel(ModelLighting *, int) { return 0; }
void releaseActorModel(ModelLighting *) {}
void initModelAnimation(ModelLighting *, int, int) {}
void updatePlayerCamera(int, Vec4 *, float, int) {}
void startCameraShot(int player, int shot, int, const Vec4 *first, const Vec4 *second,
                     const float *, const float *, const Vec4 *alternate)
{
    if (scene.update == updatePairedScene)
        assert(!player && shot == scene.firstShot);
    else
        assert(shot == 15 + player);
    assert(first == &copies[player].lighting.position);
    assert(second == &copies[2].lighting.position && alternate == second);
    ++shots;
}
void applyRotationY(Matrix4 *, const Matrix4 *, float) { assert(false); }
void setProjection(const Matrix4 *) { assert(false); }
void transformVector(Vec4 *, const Vec4 *) { assert(false); }

Actor *playerActors[2] = {cast, cast + 1};
AnimationChange actorAnimationChanges[12];
SpritePacket *spriteBuffer;
int isSessionHost() { return host; }
int blendModelAnimation(ModelLighting *model, int, unsigned, int frames)
{
    assert(frames > 0 && model->frame == 0);
    ++blends;
    return 0;
}
void rotateXYZ(Matrix4 *out, const Matrix4 *in, const Vec4 *) { *out = *in; }
int updateModelBlend(ModelLighting *) { return 1; }
int advanceModelAnimation(ModelLighting *model)
{
    ++model->frame;
    return modelEnded;
}
static int fittedModel;
float fitAnimationPose(JointPose *, ModelLighting *, int id)
{
    fittedModel = id;
    return 0;
}
int playFrameEvents(Actor *actor, ActorFrameEvent *)
{
    assert(actor == &copies[2]);
    return ++events;
}

static void tick()
{
    scene.update(&scene);
    for (int i = 0; i < allocated; ++i)
        copies[i].update(&copies[i]);
}

static void checkScene(int action, int animation, bool split, bool skip, int capacity)
{
    limit = capacity;
    modelEnded = true;
    allocated = freed = overlays = effects = shots = events = 0;
    gameFlags = split ? SplitScreen : 0;
    recentButtons[0] = recentButtons[1] = 0;
    missionStats[0] = missionStats[1] = {};
    bindings[0].mode = bindings[1].mode = 49;
    Vec4 position = {5, -10000, 2, 1};
    assert(startJointScene(cast, cast + 1, cast + 2, &position, action, 15, 16, nullptr) == &scene);
    assert(suspended && stageActors.jointSceneActive && controlLocks == 7 && timerFlags == 1 && eventBlockers == 1);
    for (int frame = 0; frame < 10 && scene.phase < 4; ++frame)
        tick();
    if (capacity == 3) {
        assert(scene.phase == 4 && jointPlayback && !stageIsActive());
        assert(effects == 1 && overlays == 8);
        for (int i = 0; i < 3; ++i) {
            assert(copies[i].action == action + i && copies[i].original == &cast[i]);
            assert(copies[i].position.y == -10000);
            assert(copies[i].partner == &copies[i == 1 ? 0 : 1]);
        }
        for (int i = 0; i < 2; ++i) {
            assert(missionStats[i].stealthKills == !split);
            assert(missionStats[i].jointStealthKills == split);
            assert(missionScore(i) == (split ? 250 : 470));
        }
        if (skip) {
            // X is mapped to B locally. Remote presses are already mapped.
            recentButtons[1] = ButtonX;
            online = true;
            tick();
            assert(scene.phase == 4);
            online = false;
            tick();
            assert(scene.phase == 100);
        } else {
            for (int frame = 0; frame < 5 && scene.phase == 4; ++frame)
                tick();
            assert(shots == 2 && events >= 2 && scene.phase == 100);
            for (int i = 0; i < 3; ++i) {
                assert(copies[i].animation == animation + i);
                assert(copies[i].requests);
            }
        }
    } else {
        assert(scene.phase == 100 && !effects && !shots);
    }
    tick();
    assert(!suspended && !eventBlockers && stageIsActive());
    assert(bindings[0].mode == -1 && bindings[1].mode == -1);
    tick();
    assert(scene.phase == 102 && cast[2].action == 24 && cast[2].animation == 41);
    tick();
    assert(freed == capacity);
    // Stand-ins have now been destroyed. Only the manager still runs.
    allocated = 0;
    for (int i = 0; i < 3; ++i)
        tick();
    assert(!jointPlayback && !stageActors.jointSceneActive && !controlLocks && timerFlags == 1);
    tick();
    assert(!timerFlags && freed == capacity + 1);
}

static void checkSelection()
{
    ActorType leads[3] = {type, type, type};
    for (int i = 0; i < 3; ++i)
        leads[i].character = i;
    Actor *first = cast, *second = cast + 1, *target = cast + 2;
    first->type = &leads[Rikimaru];
    second->type = &leads[Ayame];
    target->type = &type;
    first->health = second->health = 1;
    target->category = 1200;
    target->rotation.y = -3.1415927f;
    first->action = second->action = 0;
    second->position = {11, 12, 13, 1};
    currentStage = 19;
    assert(!tryJointKill(first, target));
    currentStage = 20;
    second->stagePosition.y = 200;
    assert(!tryJointKill(first, target));
    second->stagePosition.y = 0;
    second->stagePosition.x = 401;
    assert(!tryJointKill(first, target));
    second->stagePosition.x = 400;
    blocked = true;
    assert(!tryJointKill(first, target));
    assert(traceMask == 0x840000 && second->position.y == 12);
    second->stagePosition.y = -90;
    assert(actorSightBlocked(second, target, 3) && second->position.y == 12);
    second->stagePosition.y = 0;
    blocked = false;
    assert(!actorSightBlocked(second, target, 2) && traceMask == 0x860000);

    // Ordered pairs, both sides of the victim, and both lead slots.
    int visited = 0;
    ActorFrameEvent *tables[12];
    int tableCount = 0;
    for (int lead = 0; lead < 3; ++lead) {
        for (int partner = 0; partner < 3; ++partner) {
            if (lead == partner)
                continue;
            for (int side = 0; side < 2; ++side) {
                Actor *attacker = &cast[side], *other = &cast[1 - side];
                attacker->type = &leads[lead];
                other->type = &leads[partner];
                other->action = 0;
                attacker->position = {side ? 1.0f : -1.0f, 0, 1, 1};
                assert(tryJointKill(attacker, target));
                assert(jointLeader == side && jointScene == &scene);
                assert(scene.original[0] == attacker && scene.original[1] == other);
                assert(scene.position.y == -10000);
                bool alternate = partner == (lead == Tesshu ? Ayame : Tesshu);
                assert(scene.action == (alternate ? (side ? 9 : 97) : (side ? 2 : 94)));
                int i = 0;
                while (scene.events[i].frame != -1) {
                    assert(i < 32 && (!i || scene.events[i].frame >= scene.events[i - 1].frame));
                    ++i;
                }
                assert(scene.events[i].type == FrameEnd);
                for (int j = 0; j < tableCount; ++j)
                    assert(tables[j] != scene.events);
                tables[tableCount++] = scene.events;
                visited += i + 1;
                // End before allocation and drive the normal cleanup.
                scene.phase = 100;
                allocated = 0;
                for (int j = 0; j < 7; ++j)
                    tick();
                assert(!stageActors.jointSceneActive && !eventBlockers && !timerFlags);
            }
        }
    }
    assert(visited == 259);
    first->type = second->type = &type;
}

static void checkSharedMotion()
{
    Actor *actor = cast + 2;
    actor->sharedAnimations = motions;
    actor->shotTarget = playerActors[1];
    actor->actorIndex = 3;
    actor->flags = AnimationEnded;
    actor->combatFlags = 8;
    actor->lighting.motionFlags = 0x300;
    actor->lighting.position = {2, 3, 4, 1};
    actor->eventIndex = 42;
    online = host = true;
    modelEnded = false;
    motions[11].modelId = 4;
    playSharedAnimation(actor, 11, 0);
    AnimationChange *change = &actorAnimationChanges[3];
    assert(change->source == 1 && change->animation == 11 && change->blendFrames == 1);
    assert(actor->flags == (AnimationBlending | SharedAnimation));
    assert(actor->lighting.motionFlags == 16 && !actor->eventIndex);
    updateActorAnimation(actor);
    assert(actor->flags == SharedAnimation && fittedModel == 4);
    assert(actor->lighting.transform.rows[3].z == 4);
    actor->animationEndFrame = 2;
    updateActorAnimation(actor);
    assert(!actor->combatFlags && !actor->lighting.motionFlags && !(actor->flags & AnimationEnded));
    updateActorAnimation(actor);
    assert(actor->flags & AnimationEnded);

    stageActors.count = 1;
    stageActors.actors[0] = actor;
    Actor *player = playerActors[0];
    player->sharedAnimations = motions;
    player->shotTarget = actor;
    playSharedAnimation(player, 7, 5);
    assert(playerAnimationChanges[0].source == 2 && playerAnimationChanges[0].actorIndex == 3);
    jointPlayback = 1;
    jointLeader = 1;
    playSharedAnimation(player, 8, 4);
    assert(playerAnimationChanges[0].source == 1 && playerAnimationChanges[0].blendFrames == 4);
    host = false;
    playSharedAnimation(player, 20, 1);
    assert(playerAnimationChanges[0].animation == 8);
    host = true;
    playActorAnimation(player, 12, 0);
    assert(playerAnimationChanges[0].animation == 12 && !(player->flags & SharedAnimation));
    assert(blends > 0);
}

static void checkSolo()
{
    const float pi = 3.14159265f;
    Actor *attacker = &cast[0], *victim = &cast[2];
    Actor *targets[] = {nullptr, victim};
    ActorAction behaviors[7] = {};
    type.behaviors = behaviors;
    *attacker = *victim = {};
    currentStage = 0;
    gameFlags = 0;
    online = false;
    jointPlayback = 0;
    stageActors = {};
    attacker->type = victim->type = &type;
    attacker->animations = victim->animations = motions;
    attacker->attachment = attachments;
    attacker->attachment->id = 4;
    attacker->health = healthAfterChange[0] = 45;
    attacker->position.z = -175;
    attacker->rotation.y = pi;
    victim->health = 40;
    victim->lighting.modelId = 29;
    victim->category = 1000;
    victim->playerIndex = 2;
    assert(classifyStealthAttack(victim, attacker) == FromBehind);
    attacker->position.z = -176;
    assert(classifyStealthAttack(victim, attacker) == NoStealthAttack);
    attacker->position.z = -100;
    victim->rotation.y = pi;
    assert(classifyStealthAttack(victim, attacker) == FromFront);
    victim->rotation.y = pi / 2;
    assert(classifyStealthAttack(victim, attacker) == FromLeft);
    victim->rotation.y = -pi / 2;
    assert(classifyStealthAttack(victim, attacker) == FromRight);
    victim->rotation.y = 0;
    victim->position.y = 10;
    assert(classifyStealthAttack(victim, attacker) == AcrossStep);
    victim->position.y = 0;
    attacker->stateFlags = 0x200;
    attacker->stagePosition = attacker->position;
    attacker->lighting.rotation.y = pi;
    floorContact = true;
    assert(classifyStealthAttack(victim, attacker) == FromAbove);
    assert(attacker->position.z == -100 && attacker->position.y == 0);
    floorContact = false;
    assert(classifyStealthAttack(victim, attacker) == AcrossStep);
    attacker->stateFlags = 0;
    stageActors.alertLevel = 8;
    assert(!tryStealthAttack(attacker, targets, 2));
    stageActors.alertLevel = 0;
    assert(tryStealthAttack(attacker, targets, 2) == victim);
    assert(victim->health == 0 && victim->previousHealth == 40);
    assert(attacker->action == 38 && victim->action == 39);
    assert(attacker->partner == victim && victim->partner == attacker);
    assert(timerFlags == 1 && eventBlockers == 1);
    solo.update(&solo);
    solo.update(&solo);
    assert(!award);
    attacker->stateFlags &= ~64;
    solo.update(&solo);
    assert(!timerFlags && !eventBlockers && award == 6);
    assert(attacker->health == 85 && attacker->previousHealth == 45);
    unpairActors(victim);
    assert(!attacker->partner && !victim->partner);
}

#include "paired_scene.cpp"

int main()
{
    type.actions = actions;
    type.animations = motions;
    for (int i = 0; i < 3; ++i) {
        cast[i].type = &type;
        cast[i].animations = motions;
        cast[i].attachment = &attachments[i];
        cast[i].playerIndex = i;
        attachments[i].id = i;
    }
    actions[2] = jointAttacker<9, playActorAnimation>;
    actions[3] = jointAttacker<10, playSharedAnimation>;
    actions[4] = jointVictim<11>;
    actions[9] = jointAttacker<12, playActorAnimation>;
    actions[10] = jointAttacker<13, playSharedAnimation>;
    actions[11] = jointVictim<14>;
    actions[94] = jointAttacker<20, playActorAnimation>;
    actions[95] = jointAttacker<21, playSharedAnimation>;
    actions[96] = jointVictim<22>;
    actions[97] = jointAttacker<110, playActorAnimation>;
    actions[98] = jointAttacker<111, playSharedAnimation>;
    actions[99] = jointVictim<112>;
    gameSave.data.controls[3][0] = 1;
    assert(remapButtons(Left | Start | ButtonX, 1) == (Left | Start | ButtonB));
    checkScene(2, 9, false, false, 3);
    checkScene(9, 12, true, false, 3);
    checkScene(94, 20, false, false, 3);
    checkScene(97, 110, true, false, 3);
    checkScene(97, 110, true, true, 3);
    for (int i = 0; i < 3; ++i)
        checkScene(2, 9, false, false, i);
    checkSelection();
    checkSharedMotion();
    checkSolo();
    checkPairedScenes();
}
