#include "actor_events.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent tesshuGrabEvents[] = {
    {11, FrameSound, 57}, {12, FrameVoice, 16}, {16, FrameSound, 67},
    {98, FrameVoice, 19}, {104, FrameUnpair}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuHeldEvents[] = {
    {16, FrameBlendEyes, 7, 10}, {16, FrameBlendMouth, 1, 10}, {17, FrameVoice, 8},
    {103, FrameSound, 32}, {105, FrameVoice, 10}, {-1, FrameEnd, ~0u, ~0u}
};

void tesshuGrabAction(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30000;
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        endAttack(actor);
        actor->combatFlags |= 64;
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 0);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 7;
        ++actor->phase;
        break;
    case 2:
        playFrameEvents(actor, tesshuGrabEvents);
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~0x30040;
            releaseActorAnchors(actor);
            finishActorAction(actor, 59);
        } else if (grabTargetReleased(actor, target)) {
            actor->phase = 2;
        }
        break;
    case 3:
        actor->combatFlags &= ~0x30040;
        releaseActorAnchors(actor);
        resetActorAction(actor, 6, 6);
    }
}

void tesshuHeldAction(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    unsigned hit;
    float damage;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x4000200;
        endAttack(actor);
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        actor->lighting.rotation.y = holder->rotation.y;
        copyVector(&actor->lighting.position, &holder->lighting.position);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 0);
        actor->phase = 2;
        break;
    case 2:
        if (actor->phase != holder->phase)
            ++actor->phase;
    case 3:
        playFrameEvents(actor, tesshuHeldEvents);
        if (actor->flags & AnimationEnded) {
            damage = 25;
            hit = 0xa20003;
            if (actor->enrageTime > 0) {
                damage *= 1.25f;
                hit |= 0x400000;
            }
            damageActor(actor, damage, holder);
            actor->combatFlags &= ~64;
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            turnActor(actor, 3.1415927f);
            shakeCamera(-1, 1, 0, &actor->stagePosition);
            actor->stateFlags |= 0x200;
            applyHitReaction(actor, holder, hit);
            actor->updateAction(actor);
            break;
        }
        if (grabHolderReleased(actor, holder))
            actor->phase = 13;
        break;
    case 13:
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        actor->flags &= ~0x2000100;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        resetActorAction(actor, 16, 16);
    }
}
