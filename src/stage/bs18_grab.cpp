#include "attack_selection.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "replay_effects.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent bs18WireEvents[] = {
    {0, FrameShake, 0, 0}, {3, FrameVoice, 9, 0}, {3, FrameFootstep, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void bs18WireThrow(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        actor->stateFlags = 64;
        actor->combatFlags |= 64;
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        playActorAnimation(actor, 87, 0);
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        createNakSpark(&actor->lighting);
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[15]);
        if (stepActorDrop(actor, 10, 0.2f)) {
            finishActorDrop(actor);
            target->cameraMode = 0;
            actor->combatFlags &= ~64;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + -1.4600203f);
            releaseActorAnchors(actor);
            actor->lighting.position.x = actor->lighting.origin.x;
            actor->lighting.position.z = actor->lighting.origin.z;
            actor->lighting.motionFlags &= ~1;
            actor->combatFlags |= 8;
            finishActorAction(actor, 12);
        }
    }
}

void bs18WireVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    Vec4 normal;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x80200;
        actor->preAction = actor->postAction = idleActor;
        actor->combatFlags |= 64;
        actor->flags |= 0x40120;
        actor->flags &= ~ActorLanded;
        actor->lighting.motionFlags |= 1;
        setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 26;
        actor->lighting.rotation.y = holder->rotation.y;
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        pairActors(holder, actor);
        setActorAnchors(actor, 43);
        playSharedAnimation(actor, 88, 0);
        actor->phase = 2;
        break;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        startActorDrop(actor);
        ++actor->phase;
    case 3:
        if (stepActorDrop(actor, 10, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~0x60000;
            actor->stateFlags &= ~0x200;
            actor->combatFlags &= ~64;
            startActorDrop(actor);
            playSharedAnimation(actor, 89, 0);
            // The game prepares a vertical direction but passes the contact normal.
            zeroVector(&normal);
            normal.y = -1;
            createWireEffect(&actor->stagePosition, &actor->contactNormal, &actor->lighting);
            ++actor->phase;
            return;
        }
        break;
    case 4:
        playFrameEvents(actor, bs18WireEvents);
        if (stepActorDrop(actor, 1, 0.2f)) {
            finishActorDrop(actor);
            spawnMaterialEffect(actor, &actor->position);
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 1.5707964f);
            releaseActorAnchors(actor);
            playActorAnimation(actor, 43, 0);
            actor->impact.downAnimation = 43;
            actor->impact.getUpAnimation = 44;
            actor->impact.knockedDown = 1;
            actor->impact.delay = 0;
            actor->enemyDelay = 120;
            ++actor->phase;
        }
        break;
    case 5:
        playerKnockdown(actor);
        return;
    }
    if (!(holder->stateFlags & 64))
        actor->cameraMode = 0;
}

void bs18Grab(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30000;
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        target = actor->grabPartner;
        if (grabTargetReleased(actor, target)) {
            if (actor->lighting.frame >= 150)
                actor->phase = 50;
            else
                actor->phase = 100;
            break;
        }
    case 50:
        if (actor->flags & AnimationEnded)
            actor->phase = 100;
        break;
    case 100:
        actor->combatFlags &= ~0x30040;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
    playFrameEvents(actor, actor->type->eventLists[12]);
}

void bs18Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    Actor *gun;
    Vec4 forward;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 27;
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = holder->rotation.y;
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        pairActors(holder, actor);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->phase != holder->phase)
            ++actor->phase;
    case 3:
        if (actor->flags & AnimationEnded) {
            damageActor(actor, 25, holder);
            actor->combatFlags &= ~64;
            gun = actor->grabPartner;
            forward.x = -sine(gun->lighting.rotation.y);
            forward.z = -cosine(gun->lighting.rotation.y);
            forward.y = forward.w = 0;
            createGunFire(&gun->lighting, &forward);
            shakeCamera(-1, 1, 0, &actor->stagePosition);
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            applyHitReaction(actor, holder, 16);
            actor->updateAction(actor);
            return;
        }
        if (grabHolderReleased(actor, holder))
            actor->phase = 13;
        break;
    case 13:
        actor->flags &= ~0x2000100;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        releaseHorizontalAnchors(actor);
        resetActorAction(actor, 4, 4);
    }
    if (actor->flags & 0x2000000)
        actor->viewHeight = holder->stagePosition.y;
}

void selectBs18Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    switch (holder->attachment->id) {
    default:
        actor->updateAction = bs18Held;
        bs18Held(actor);
        break;
    case 17: case 21:
        actor->updateAction = standardEnemyHeld;
        standardEnemyHeld(actor);
    }
}
