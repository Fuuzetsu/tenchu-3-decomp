#include "actor_events.h"
#include "damage_contact.h"
#include "enemy.h"
#include "player_camera.h"
#include "scene_actor.h"
#include "screen.h"

JointScene *createPairedScene(Actor *first, Actor *second, Actor *victim, const Vec4 *position,
                              int action, int shot, ActorFrameEvent *events)
{
    JointScene *scene = (JointScene *)createTask(updatePairedScene, 150, sizeof(JointScene), "JNT_S");
    if (scene) {
        victim->postAction = idleActor;
        victim->preAction = victim->postAction;
        victim->updateAction = victim->preAction;
        scene->group = 0x80;
        scene->original[0] = first;
        scene->original[1] = second;
        scene->original[2] = victim;
        scene->firstShot = shot;
        scene->actors[2] = 0;
        scene->actors[1] = 0;
        scene->actors[0] = 0;
        copyVector(&scene->position, position);
        scene->index = 0;
        scene->phase = 0;
        scene->unknown54 = 0;
        scene->unknown50 = 0;
        scene->action = action;
        scene->events = events;
        setGameplaySuspension(1);
        blockActorEvents();
        controlLocks |= 7;
        timerFlags |= 1;
    }
    return scene;
}

int startPairedScene(Actor *attacker, Actor *target)
{
    Actor *first = 0;
    Actor *helper = 0;
    ActorFrameEvent *commands = 0;
    int sequence = 0;
    int animation;
    Vec4 position;
    stageActors.jointSceneActive = 1;
    switch (currentStage) {
    case 0:
        position.x = 2250;
        position.y = 566;
        position.z = -9250;
        break;
    case 4:
        position.x = 14573;
        position.y = -3549;
        position.z = -6038;
        break;
    case 18:
        copyVector(&position, &attacker->stagePosition);
        position.y -= 10000;
        break;
    case 30:
        position.x = 0;
        position.y = 8000;
        position.z = 0;
    }
    position.w = 1;
    switch (attacker->lighting.modelId) {
    case 50:
        first = attacker;
        helper = pendingDefeatSource;
        commands = em15PairedEvents;
        sequence = 41;
        animation = 12;
        break;
    case 20:
        first = attacker;
        helper = attacker;
        commands = bs05PairedEvents;
        sequence = 43;
        animation = 12;
        break;
    default:
        return 0;
    }
    if (!helper)
        return 0;
    if (1.0f > helper->health)
        return 0;
    createPairedScene(first, helper, target, &position, animation, sequence, commands);
    return 1;
}

void updatePairedScene(void *task)
{
    JointScene *playback = (JointScene *)task;
    Actor *attacker = 0;
    Actor *helper = 0;
    Actor *victim = 0;
    Actor *real = 0;
    switch (playback->phase) {
    case 0:
        real = playback->original[playback->index];
        attacker = (Actor *)createTask(loadJointActor, 9100, sizeof(Actor), "EFAKE");
        if (attacker) {
            attacker->flags = 0;
            attacker->phase = 0;
            attacker->phaseFrame = 0;
            attacker->requests = 0;
            attacker->category = 9000;
            attacker->type = real->type;
            attacker->animations = real->type->animations;
            attacker->actionBlends = real->type->actionBlends;
            attacker->playerIndex = real->playerIndex > 1 ? 0 : real->playerIndex;
            attacker->original = real->original;
            initBody(attacker, &real->position, &real->lighting.rotation, real->radius, real->height, 9000);
            copyVector(&attacker->position, &playback->position);
            attacker->group = 0x80;
            playback->actors[playback->index] = attacker;
            ++playback->index;
            if (playback->index >= 3) {
                playback->index = 0;
                ++playback->phase;
            }
        } else {
            playback->phase = 100;
        }
        break;
    case 1:
        attacker = playback->actors[playback->index];
        real = playback->original[playback->index];
        attacker->attachment = createAttachment(real->attachment->id, 5, &attacker->lighting, attacker);
        setAttachmentVisibility(&attacker->lighting, !(real->lighting.renderFlags & 0x100000), 0);
        ++playback->index;
        if (playback->index >= 3)
            ++playback->phase;
        break;
    case 2:
        if ((playback->actors[0]->flags & ActorReady) && (playback->actors[1]->flags & ActorReady) &&
            (playback->actors[2]->flags & ActorReady))
            ++playback->phase;
        break;
    case 3:
        attacker = playback->actors[0];
        helper = playback->actors[1];
        victim = playback->actors[2];
        attacker->flags |= ActorActive;
        attacker->shotTarget = attacker;
        attacker->shotSubject = victim;
        attacker->partner = helper;
        attacker->shotId = playback->firstShot;
        if (playback->original[0]->lighting.renderFlags & 0x1000)
            attacker->lighting.renderFlags |= 0x1000;
        helper->flags |= ActorActive;
        helper->shotTarget = helper;
        helper->shotSubject = victim;
        helper->partner = attacker;
        helper->sharedAnimations = playback->original[0]->type->animations;
        helper->updateAction = playback->original[0]->type->actions[13];
        helper->action = 13;
        if (playback->original[1]->lighting.renderFlags & 0x1000)
            helper->lighting.renderFlags |= 0x1000;
        victim->flags |= ActorActive;
        victim->shotTarget = attacker;
        victim->shotSubject = victim;
        victim->partner = helper;
        victim->sharedAnimations = playback->original[0]->type->animations;
        victim->updateAction = playback->original[0]->type->actions[14];
        victim->action = 14;
        victim->events = playback->events;
        victim->original = attacker;
        if (playback->original[2]->lighting.renderFlags & 0x1000)
            victim->lighting.renderFlags |= 0x1000;
        playback->original[0]->appearanceTimer = 0;
        playback->original[1]->appearanceTimer = 0;
        startPairedEffect(playback, 0);
        ++playback->phase;
        break;
    case 4:
        attacker = playback->actors[0];
        setActorAction(attacker, playback->action);
        ++playback->phase;
    case 5:
        if (playback->actors[0]->requests && playback->actors[1]->requests && playback->actors[2]->requests)
            playback->phase = 100;
        return;
    case 100:
        if (playback->actors[0])
            removeJointActor(playback->actors[0]);
        if (playback->actors[1])
            removeJointActor(playback->actors[1]);
        if (playback->actors[2])
            removeJointActor(playback->actors[2]);
        allowActorEvents();
        setGameplaySuspension(0);
        ++playback->phase;
        return;
    case 101:
        resetActorAction(playback->original[0], 0, 0);
        resetActorAction(playback->original[1], 0, 0);
        playback->original[2]->lighting.rotation.x = 0;
        playback->original[2]->impact.reaction = 1;
        playback->original[2]->actorSerial = 0;
        playback->original[2]->damageSource = playback->original[0];
        playback->original[2]->damageCategory = playback->original[0]->category;
        setActorAction(playback->original[2], 85);
        ++playback->phase;
        playback->index = 4;
        playback->unknown4c = 0;
        return;
    case 102:
        --playback->index;
        if (playback->index > 0)
            break;
        ++playback->phase;
    case 103:
        controlLocks &= ~7;
        if (playerCameras[0])
            playerCameras[0]->mode = -1;
        ++playback->phase;
        return;
    case 104:
        stageActors.jointSceneActive = 0;
        timerFlags &= ~1;
        destroyTask((Task *)task);
        return;
    }
    drawScreenQuad(0xffffff, 0xff808080, 1, 1);
}
