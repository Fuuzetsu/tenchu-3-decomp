#include "actor_events.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "screen.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent ayameHeldEvents[] = {
    {4, FrameSound, 6}, {4, FrameBlendEyes, 7, 10}, {4, FrameBlendMouth, 1, 10},
    {49, FrameFootstep, 6}, {54, FrameSound, 32}, {54, FrameVoice, 8}, {-1, FrameEnd, ~0u, ~0u}
};

void ayameGrabAction(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000200;
        endAttack(actor);
        actor->flags |= 0xa0;
        actor->preAction = actor->postAction = idleActor;
        actor->appearanceTimer = 0;
        ++actor->phase;
        break;
    case 1:
        copyVector(&actor->lighting.position, &target->lighting.position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 0);
        pairActors(actor, target);
        actor->lighting.motionFlags |= 1;
        actor->cameraMode = 49;
        actor->shotId = 7;
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 56) {
            actor->flags |= 0x400000;
            unpairActors(actor);
            actor->phase = 3;
        } else if (grabTargetReleased(actor, target)) {
            setActorAction(actor, 28);
            break;
        }
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        startActorDrop(actor);
        actor->phase = 4;
    case 4:
        if (absoluteValue(actor->stagePosition.y - target->stagePosition.y) > 220)
            actor->cameraMode = 0;
        if (stepActorDrop(actor, 7, 0.7f)) {
            finishActorDrop(actor);
            actor->lighting.motionFlags &= ~1;
            releaseHorizontalAnchors(actor);
            actor->lighting.position.x = actor->stagePosition.x;
            actor->lighting.position.z = actor->stagePosition.z;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 190, 0);
            actor->phase = 5;
        }
        break;
    case 5:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~64;
            actor->flags &= ~0x400000;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 0, 0);
        }
    }
}

void ayameHeldAction(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 0);
        actor->flags |= 0x4021a0;
        setActorAnchors(actor, 0);
        actor->lighting.motionFlags |= 0x100;
        playSharedAnimation(actor, 191, 0);
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        actor->viewHeight = actor->lighting.position.y;
        actor->cameraMode = 0;
        startActorDrop(actor);
        break;
    case 1:
        if (actor->lighting.frame >= 54) {
            damageActor(actor, 10, actor->grabPartner);
            if (!isPlayerActor(actor)) {
                displayActorHealth(actor, holder, 1, actorEffect(actor) ? 1 : 0);
            } else if (onlineSessionActive() && holder && isPlayerActor(holder)) {
                displayActorHealth(actor, holder, 1, actorEffect(actor) ? 1 : 0);
            }
            shakeCamera(-1, 1, 0, &actor->lighting.position);
            actor->phase = 2;
        } else if (grabHolderReleased(actor, actor->grabPartner)) {
            actor->phase = 13;
            break;
        }
    case 2:
        playFrameEvents(actor, ayameHeldEvents);
        if (stepActorDrop(actor, 0.77f, 0.2f)) {
            finishActorDrop(actor);
            releaseHorizontalAnchors(actor);
            playActorSound(8, actor);
            actor->flags &= ~0x400000;
            actor->combatFlags |= 8;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y - 2.8015938f);
            playActorAnimation(actor, 43, 0);
            actor->flags &= ~ActorInEvent;
            actor->stateFlags = 0x801400;
            // The timer setter applies a second conversion on a 50 Hz console.
            setKnockdownTime(actor, isPlayerActor(actor) ? (gameFlags & Timing50Hz ? 50 : 60)
                                                         : (gameFlags & Timing50Hz ? 100 : 120));
            actor->impact.downAnimation = 43;
            actor->impact.getUpAnimation = 44;
            actor->impact.knockedDown = 1;
            actor->impact.drift = 0;
            actor->phaseFrame = 0;
            actor->phase = 3;
        }
        break;
    case 3:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    case 13:
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->flags &= ~0x2000100;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        resetActorAction(actor, 16, 16);
    }
}
