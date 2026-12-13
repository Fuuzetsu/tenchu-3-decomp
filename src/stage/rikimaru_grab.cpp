#include "actor_events.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "screen.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent rikimaruGrabEvents[] = {
    {27, FrameEffect, 1, 2}, {27, FrameFootstep, 2}, {48, FrameSound, 67},
    {50, FrameEffect, 1, 3}, {50, FrameFootstep, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruCarryEvents[] = {
    {33, FrameEffect, 1, 2}, {33, FrameFootstep, 2}, {56, FrameEffect, 1, 3},
    {56, FrameFootstep, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent thrownLandingEvents[] = {
    {2, FrameMaterialEffect, 999}, {2, FrameFootstep, 8}, {-1, FrameEnd, ~0u, ~0u}
};

#define FIVE_DEGREES 0.08726647f

void rikimaruGrabAction(Actor *actor)
{
    float step, targetAngle;
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->flags |= 32;
        setActorAnchors(actor, 191);
        playActorAnimation(actor, 189, 4);
        ++actor->phase;
        actor->appearanceTimer = 0;
        actor->grabTimer = (gameFlags & Timing50Hz ? 100 : 120) + randomBelow(42) * 10;
        return;
    case 1:
        playFrameEvents(actor, rikimaruGrabEvents);
        target = actor->grabPartner;
        if (grabTargetReleased(actor, target)) {
            actor->phase = 7;
            break;
        }
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 191, 0);
            releaseActorAnchors(actor);
            ++actor->phase;
        }
        return;
    case 2:
        if (grabTargetReleased(actor, target)) {
            actor->phase = 7;
            break;
        }
        if (!actor->stickSpeed)
            break;
        playActorAnimation(actor, 198, 0);
        actor->impact.grabHeading = actor->stickHeading;
        ++actor->phase;
    case 3:
        if (grabTargetReleased(actor, target)) {
            actor->phase = 7;
            break;
        }
        playFrameEvents(actor, rikimaruCarryEvents);
        targetAngle = wrapAngle(actor->impact.grabHeading - actor->lighting.rotation.y);
        if (targetAngle <= -FIVE_DEGREES)
            step = -FIVE_DEGREES;
        else if (targetAngle >= FIVE_DEGREES)
            step = FIVE_DEGREES;
        else {
            step = targetAngle;
            actor->phase = 4;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + step);
        break;
    case 4:
        if (grabTargetReleased(actor, target)) {
            actor->phase = 7;
            break;
        }
        playFrameEvents(actor, rikimaruCarryEvents);
        if (!actor->stickSpeed) {
            playActorAnimation(actor, 191, 0);
            actor->phase = 2;
            break;
        }
        targetAngle = wrapAngle(actor->stickHeading - actor->lighting.rotation.y);
        if (targetAngle <= -FIVE_DEGREES)
            step = -FIVE_DEGREES;
        else if (targetAngle >= FIVE_DEGREES)
            step = FIVE_DEGREES;
        else
            step = targetAngle;
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + step);
        addActorMovement(actor, actor->lighting.rotation.y, 1.4f);
        break;
    case 5:
        if (actor->lighting.frame >= 33) {
            playActorSound(48, actor);
            unpairActors(actor);
            actor->combatFlags &= ~64;
            ++actor->phase;
        }
    case 6:
        if (!(actor->flags & AnimationEnded))
            return;
        actor->phase = 7;
    case 7:
        actor->combatFlags &= ~64;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
        return;
    }

    if (--actor->grabTimer < 0) {
        releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 183, 0);
        unpairActors(actor);
        actor->phase = 6;
        return;
    }
    if (!(actor->buttons & ButtonB)) {
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 190, 0);
        actor->cameraMode = 49;
        actor->shotId = 7;
        actor->shotTarget = actor;
        actor->shotSubject = target;
        actor->phase = 5;
    }
}

void rikimaruHeldAction(Actor *actor)
{
    int anim;
    Actor *attacker = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x4000000;
        endAttack(actor);
        pairActors(attacker, actor);
        actor->flags |= 0x24021a0;
        copyVector(&actor->lighting.position, &attacker->lighting.position);
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 0);
        setActorAnchors(actor, 0);
        actor->lighting.motionFlags |= 0x100;
        playSharedAnimation(actor, 193, 3);
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 1:
        if (grabHolderReleased(actor, attacker)) {
            actor->phase = 12;
            return;
        }
        copyVector(&actor->lighting.position, &attacker->lighting.position);
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 0);
        if (actor->phase != attacker->phase) {
            actor->bodyType = 0;
            actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
            actor->stateFlags |= 0x200;
            actor->flags &= ~0x400000;
            playSharedAnimation(actor, 195, 0);
            copyVector(&actor->lighting.position, &attacker->lighting.position);
            actor->lighting.motionFlags &= ~1;
            ++actor->phase;
        }
        break;
    case 2: case 3: case 4:
        actor->lighting.rotation.y = turnHeading(attacker->rotation.y, 3.1415927f);
        if (grabHolderReleased(actor, attacker)) {
            actor->phase = 12;
            return;
        }
        copyVector(&actor->lighting.position, &attacker->lighting.position);
        anim = actor->animation;
        actor->phase = attacker->phase;
        switch (attacker->phase) {
        case 2:
            anim = 195;
            break;
        case 4:
            anim = 199;
            actor->lighting.motionFlags &= ~1;
            break;
        case 5:
            setActorAnchors(actor, 41);
            anim = 194;
            actor->lighting.motionFlags |= 1;
            actor->flags &= ~0x800;
            actor->cameraMode = 49;
            actor->shotId = 7;
            break;
        case 6:
            actor->impact.launchAnimation = 27;
            actor->impact.fallAnimation = 28;
            actor->impact.downAnimation = 41;
            actor->impact.getUpAnimation = 42;
            actor->impact.knockedDown = 0;
            actor->impact.drift = 0;
            actor->impact.delay = 0;
            actor->phase = 12;
        }
        if (actor->animation != anim)
            playSharedAnimation(actor, anim, 0);
        break;
    case 5:
        actor->bodyType = 2;
        startThrownContact(actor, 5, 0x860082, 5);
        actor->stateFlags = 0x1200;
        actor->lighting.motionFlags |= 1;
        actor->flags |= 0x40000;
        actor->flags &= ~0x2900;
        ++actor->phase;
        break;
    case 6:
        if (actor->flags & AnimationEnded) {
            actor->dropSpeed = 7.7f;
            actor->speedDecay = 0;
            actor->postAction = stepThrownActor;
            actor->flags &= ~0x2000000;
            actor->combatFlags &= ~64;
            ++actor->phase;
        }
    case 7:
        if (actor->flags & ActorLanded) {
            if (isPlayerActor(actor))
                vibrate(actor->playerIndex, 1, 100, 30);
            shakeCamera(-1, 1, 0, &actor->lighting.position);
            playActorSound(8, actor);
            playActorVoice(actor, 10);
            endThrownContact(actor);
            damageActor(actor, 10, actor->grabPartner, 0);
            if (!isPlayerActor(actor)) {
                displayActorHealth(actor, attacker, 1, actorEffect(actor) ? 1 : 0);
            } else if (onlineSessionActive() && attacker && isPlayerActor(attacker)) {
                displayActorHealth(actor, attacker, 1, actorEffect(actor) ? 1 : 0);
            }
            actor->lighting.motionFlags &= ~1;
            actor->flags &= ~0x2060000;
            actor->combatFlags &= ~64;
            actor->stagePosition.x = actor->landingPosition.x;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stagePosition.z = actor->landingPosition.z;
            turnActor(actor, 3.1415927f);
            playSharedAnimation(actor, 197, 0);
            alignSharedMotion(actor, 197);
            actor->preAction = actor->postAction = idleActor;
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x1000;
            actor->phase = 8;
            startActorDrop(actor);
        }
        break;
    case 8:
        playFrameEvents(actor, thrownLandingEvents);
        if (!stepActorDrop(actor, 0.77f, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x1400;
        actor->lighting.motionFlags &= ~1;
        releaseHorizontalAnchors(actor);
        actor->combatFlags |= 8;
        playActorAnimation(actor, 41, 0);
        actor->grabTimer = isPlayerActor(actor) ? 0 : 120;
        if (gameFlags & Timing50Hz)
            actor->grabTimer = (short)(actor->grabTimer * 50.0f / 60.0f);
        actor->impact.downAnimation = 41;
        actor->impact.getUpAnimation = 42;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->phaseFrame = 0;
        ++actor->phase;
    case 9:
        ++actor->phase;
    case 10:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    case 12:
        actor->cameraMode = 10;
        actor->flags &= ~0x2000900;
        actor->bodyType = 2;
        actor->stateFlags = 0x1200;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0002);
        actor->updateAction(actor);
        return;
    }
    if (isPlayerActor(actor)) {
        if (actor->flags & 0x100)
            actor->viewHeading = turnHeading(attacker->lighting.rotation.y, 3.1415927f);
        if (actor->flags & 0x2000000)
            actor->viewHeight = attacker->stagePosition.y;
    }
}
