#include "scene_actor.h"
#include "player_camera.h"
#include "camera_control.h"

void releaseScenePlayer(void *task)
{
    Actor *actor = (Actor *)task;
    switch (actor->releasePhase) {
    case 0:
        ++actor->releasePhase;
        break;
    case 1:
        releaseActorModel(&actor->lighting);
        destroyTask(actor);
        break;
    }
}

void removeScenePlayer(Actor *actor)
{
    actor->update = releaseScenePlayer;
    actor->alternate = 0;
    actor->lighting.renderFlags |= 0x400;
    actor->releasePhase = 0;
}

int scenePlayerFinished(Actor *actor)
{
    return actor->requests;
}

int activateScenePlayer(Actor *actor)
{
    return activateActor(actor);
}

void drawSceneActor(void *task)
{
    Actor *actor = (Actor *)task;
    drawActorModel(&actor->lighting, 2);
}

void scenePlayerAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->alternate = drawSceneActor;
        playActorAnimation(actor, 173, 0);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 174, 0);
            ++actor->phase;
            actor->phaseFrame = 0;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~AnimationEnded;
            ++actor->phaseFrame;
        }
        if (actor->phaseFrame > 3) {
            playActorAnimation(actor, 175, 0);
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 176, 0);
            ++actor->phase;
        }
        break;
    case 4:
        if (actor->flags & AnimationEnded) {
            actor->requests = 1;
            ++actor->phase;
        }
        break;
    }
}

void updateSceneActor(void *task)
{
    Actor *actor = (Actor *)task;
    actor->updateAction(actor);
    updateActorAnimation(actor);
    drawActorModel(&actor->lighting, 2);
    updatePlayerCamera(0, &actor->lighting.position, actor->lighting.rotation.y, 0);
}

void loadScenePlayer(void *task)
{
    Actor *actor = (Actor *)task;
    ActorAnimation *animation;

    switch (actor->phase) {
    case 0:
        if (!loadActorModel(&actor->lighting, actor->type->appearance, 0))
            break;
        ++actor->phase;
        // Fall through once the model is available.
    case 1:
        animation = actor->animations;
        initModelAnimation(&actor->lighting, animation->bank, animation->offset);
        copyVector(&actor->lighting.position, &actor->position);
        copyVector(&actor->stagePosition, &actor->position);
        zeroVector(&actor->lighting.rotation);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        actor->updateAction = scenePlayerAction;
        ++actor->phase;
        // Fall through.
    case 2:
        actor->flags |= ActorReady;
        ++actor->phase;
        // Fall through.
    case 3:
        if (actor->flags & ActorActive) {
            actor->update = updateSceneActor;
            actor->phase = 0;
        }
        break;
    }
}

Actor *createScenePlayer(short index, const Vec4 *position)
{
    Actor *player = playerActors[index];
    if (!player)
        return 0;
    Actor *performer = (Actor *)createTask(loadScenePlayer, 150, sizeof(Actor), "SSPLY");
    if (performer) {
        performer->requests = 0;
        performer->flags = 0;
        performer->releasePhase = 0;
        performer->phase = 0;
        performer->type = player->type;
        performer->animations = performer->type->animations;
        performer->actionBlends = performer->type->actionBlends;
        performer->playerIndex = player->playerIndex;
        copyVector(&performer->position, position);
        initBody(performer, &performer->position, &performer->lighting.rotation,
                 performer->type->radius, performer->type->height, performer->type->category);
        unlockPlayerView(player->playerIndex);
        if (player->cameraMode >= 37 && player->cameraMode <= 40)
            player->cameraMode = FollowCamera;
    }
    return performer;
}

void releaseJointActor(void *task)
{
    Actor *actor = (Actor *)task;
    switch (actor->releasePhase) {
    case 0:
        freeAttachment(actor->attachment);
        ++actor->releasePhase;
        break;
    case 1:
        releaseActorModel(&actor->lighting);
        ++actor->releasePhase;
        break;
    case 2:
        destroyTask(actor);
        break;
    }
}

void removeJointActor(Actor *actor)
{
    actor->update = releaseJointActor;
    actor->alternate = 0;
    actor->lighting.renderFlags |= 0x400;
    actor->releasePhase = 0;
}

void loadJointActor(void *task)
{
    Actor *actor = (Actor *)task;
    ActorAnimation *animation;

    switch (actor->phase) {
    case 0:
        if (!loadActorModel(&actor->lighting, actor->type->appearance, 0))
            break;
        ++actor->phase;
        // Fall through.
    case 1:
        animation = actor->animations;
        initModelAnimation(&actor->lighting, animation->bank, animation->offset);
        copyVector(&actor->lighting.position, &actor->position);
        copyVector(&actor->stagePosition, &actor->position);
        zeroVector(&actor->lighting.rotation);
        zeroVector(&actor->rotation);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        ++actor->phase;
        // Fall through.
    case 2:
        actor->flags |= ActorReady;
        ++actor->phase;
        // Fall through.
    case 3:
        if (actor->flags & ActorActive) {
            actor->update = updateSceneActor;
            actor->phase = 0;
        }
        break;
    }
}
