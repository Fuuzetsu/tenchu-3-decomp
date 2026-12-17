#include "bs21_actions.h"
#include "enemy.h"
#include "grab_action.h"
#include "replay_effects.h"
#include "screen.h"
#include "stealth.h"

void bs21Grab(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->flags &= ~0x400;
        actor->flags |= 0x400000;
        setActorAnchors(actor, 0);
        actor->lighting.motionFlags |= 1;
        playActorAnimation(actor, 189, 6);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 2) {
            playActorVoice(actor, 19);
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~0x30040;
            actor->flags &= ~0x400000;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            releaseHorizontalAnchors(actor);
            actor->lighting.motionFlags &= ~1;
            resetActorAction(actor, 0, 0);
        }
    }
}

void bs21Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x4000200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 6);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 13) {
            playActorSound(33, actor);
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= 100) {
            unpairActors(actor->grabPartner);
            ++actor->phase;
        }
    case 4:
        if (stepActorDrop(actor, 0.77f, 0.2f)) {
            finishActorDrop(actor);
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            releaseHorizontalAnchors(actor);
            actor->flags &= ~0x100;
            actor->lighting.motionFlags &= ~1;
            actor->lighting.motionFlags |= 0x100;
            finishActorAction(actor, 59);
        }
    }
}

void selectBs21Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    switch (holder->attachment->id) {
    default:
        actor->updateAction = bs21Held;
        bs21Held(actor);
        break;
    case 17: case 21:
        actor->updateAction = standardEnemyHeld;
        standardEnemyHeld(actor);
    }
}

void bs21Capture(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        endAttack(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 193, 8);
        playActorSound(5, actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame == 7)
            drawScreenQuad(0xffffff, 0xff808080, 1, 1);
        playFrameEvents(actor, actor->type->eventLists[15]);
        if (target->action != 39) {
            actor->phase = 100;
            break;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->lighting.motionFlags |= 0x300;
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
        break;
    case 100:
        releaseActorAnchors(actor);
        playActorAnimation(actor, 5, 8);
        ++actor->phase;
    case 101:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        actor->lighting.motionFlags |= 0x101;
        finishActorAction(actor, 52);
    }
}

void bs21CaptureVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 64;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 53;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        actor->flags &= ~AnchorsSet;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 194, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->lighting.frame < 350) {
            if (holder->phase == 1 && holder->action != 38) {
                actor->phase = 100;
                break;
            }
        } else {
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame == 350)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->cameraMode = 0;
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 41;
        actor->impact.getUpAnimation = 42;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 0;
        actor->knockdownTime = 60;
        releaseActorAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 4:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    case 100:
        actor->cameraMode = 0;
        actor->flags &= ~0x2000100;
        actor->stateFlags = 0x1200;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0002);
        actor->updateAction(actor);
    }
}
