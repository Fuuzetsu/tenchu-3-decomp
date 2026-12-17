#include "actor_events.h"
#include "camera_control.h"
#include "duel.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void pl20Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        endAttack(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 4);
        ++actor->phase;
        break;
    case 1:
        if (grabTargetReleased(actor, target))
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 190, 0);
        releaseActorAnchors(actor);
        ++actor->phase;
        break;
    case 2:
        if (grabTargetReleased(actor, target))
            actor->phase = 100;
        playActorAnimation(actor, 191, 0);
        unpairActors(actor);
        ++actor->phase;
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        releaseActorAnchors(actor);
        actor->combatFlags &= ~0x30040;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}

void pl20Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 0x100;
        actor->lighting.motionFlags |= 1;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        endAttack(actor);
        playSharedAnimation(actor, 192, 4);
        ++actor->phase;
        break;
    case 1:
        copyVector(&actor->lighting.position, &holder->lighting.position);
        if (actor->phase != holder->phase) {
            actor->stateFlags |= 0x200;
            actor->flags &= ~0x400000;
            actor->lighting.motionFlags &= ~1;
            playSharedAnimation(actor, 193, 0);
            copyVector(&actor->lighting.position, &holder->lighting.position);
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
            ++actor->phase;
            break;
        }
        if (grabHolderReleased(actor, holder))
            actor->phase = 13;
        break;
    case 2:
        copyVector(&actor->lighting.position, &holder->lighting.position);
        if (holder->phase == 3) {
            actor->lighting.motionFlags |= 1;
            setActorAnchors(actor, 41);
            playSharedAnimation(actor, 194, 0);
            ++actor->phase;
        }
        break;
    case 3:
        actor->stateFlags = 0x1200;
        actor->flags |= 0x40000;
        actor->flags &= ~0x2900;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 4:
        if (actor->flags & AnimationEnded) {
            actor->dropSpeed = 7.7f;
            actor->speedDecay = 0;
            actor->postAction = stepThrownActor;
            actor->flags &= ~0x2000000;
            actor->combatFlags &= ~64;
            ++actor->phase;
        }
    case 5:
        if (!(actor->flags & ActorLanded))
            break;
        shakeCamera(-1, 2, 0, &actor->stagePosition);
        playActorSound(8, actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~0x2060000;
        actor->combatFlags &= ~64;
        damageActor(actor, 10, actor->grabPartner);
        if (!isPlayerActor(actor))
            displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
        actor->stagePosition.x = actor->landingPosition.x;
        actor->lighting.position.y = actor->landingPosition.y;
        actor->stagePosition.z = actor->landingPosition.z;
        playSharedAnimation(actor, 195, 0);
        alignSharedMotion(actor, 195);
        actor->preAction = actor->postAction = idleActor;
        actor->lighting.motionFlags |= 1;
        actor->stateFlags = 0x1000;
        actor->phase = 6;
    case 6:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 41;
        actor->impact.getUpAnimation = 42;
        actor->impact.knockedDown = 1;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 0;
        releaseActorAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 7:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    case 13:
        reattachActor(actor);
        actor->cameraMode = 10;
        actor->flags &= ~0x2000100;
        actor->stateFlags = 0x1200;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0002);
        actor->updateAction(actor);
    }
}
