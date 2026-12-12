// Drive the joint stealth kill task frame by frame without the renderer.
#include "scene_actor.h"
#include "actor_animation.h"
#include "player_camera.h"
#include "camera_control.h"
#include "save.h"
#include "results.h"
#include "screen.h"
#include <cassert>
#include <cstring>

static JointScene scene;
static Actor copies[3], cast[3];
static ActorType type;
static ActorAttachment attachments[3];
static ActorAction actions[100];
static ActorAnimation motions[177];
static PlayerCamera bindings[2];
static int allocated, freed, limit, overlays, effects, shots, events;
static bool online, host, modelEnded;
static int blends;
static short suspended;

int playerPort[2] = {2, 3};
SaveData gameSave;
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
    if (!strcmp(name, "JNT_S")) {
        assert(priority == 150 && size == sizeof(scene));
        scene = {};
        scene.update = callback;
        return &scene;
    }
    assert(!strcmp(name, "FAKE") && priority == 9100 && size == sizeof(Actor));
    if (allocated >= limit)
        return nullptr;
    Actor *actor = &copies[allocated++];
    *actor = {};
    actor->update = callback;
    return actor;
}
void destroyTask(Task *) { ++freed; }
void initBody(CollisionBody *actor, const Vec4 *, const Vec4 *, float, float, short category)
{
    actor->category = category;
}
void setAttachmentVisibility(ModelLighting *, int, int) {}
ActorAttachment *createAttachment(int id, int mode, ModelLighting *, Actor *actor)
{
    assert(id == actor - copies && mode == 5);
    return &attachments[id];
}
void freeAttachment(ActorAttachment *) {}
int loadActorModel(ModelLighting *, int, int) { return 1; }
void drawActorModel(ModelLighting *, int) {}
void releaseActorModel(ModelLighting *) {}
void initModelAnimation(ModelLighting *, int, int) {}
void updatePlayerCamera(int, Vec4 *, float, int) {}
void startCameraShot(int player, int shot, int, const Vec4 *first, const Vec4 *second,
                     const float *, const float *, const Vec4 *alternate)
{
    assert(shot == 15 + player && first == &copies[player].lighting.position);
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
float changeModel(SpritePacket *, ModelLighting *model, int id)
{
    model->modelId = id;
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
            assert(missionStats[i].penaltyCount == split);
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
    assert(actor->flags == SharedAnimation && actor->lighting.modelId == 4);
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
    gameSave.controls[3][0] = 1;
    assert(remapButtons(Left | Start | ButtonX, 1) == (Left | Start | ButtonB));
    checkScene(2, 9, false, false, 3);
    checkScene(9, 12, true, false, 3);
    checkScene(94, 20, false, false, 3);
    checkScene(97, 110, true, false, 3);
    checkScene(97, 110, true, true, 3);
    for (int i = 0; i < 3; ++i)
        checkScene(2, 9, false, false, i);
    checkSharedMotion();
}
