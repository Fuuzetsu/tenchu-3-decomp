#include "actor_events.h"
#include "controller.h"
#include "damage_contact.h"
#include "em08_actions.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void em08Grab(Actor *actor)
{
    Actor *target = 0;
    target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 0);
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[10]);
        switch (actor->lighting.frame) {
        case 80: case 108:
            em08GrabHit(actor, 5);
            break;
        case 120:
            em08GrabHit(actor, 5);
        }
        if (stepActorDrop(actor, 9, 0.2f)) {
            finishActorDrop(actor);
            unpairActors(actor);
            actor->combatFlags &= ~0x30040;
            actor->lighting.motionFlags &= ~1;
            actor->stateFlags = 0x801000;
            actor->impact.downAnimation = 41;
            actor->impact.getUpAnimation = 42;
            actor->impact.knockedDown = 1;
            actor->impact.drift = 0;
            actor->enemyDelay = 30;
            actor->phaseFrame = 0;
            actor->lighting.motionFlags |= 0x100;
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 2.7052605f);
            releaseHorizontalAnchors(actor);
            playActorAnimation(actor, actor->impact.downAnimation, 0);
            ++actor->phase;
        }
        break;
    case 2:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    }
}

void em08GrabHit(Actor *actor, int damage)
{
    float amount;
    int killed = 0;
    Actor *victim;
    Vec4 cut;
    actor->damage = (float)damage;
    actor->damageFlags = 0;
    victim = actor->shotSubject;
    amount = protectedDamage(victim, actor);
    victim->impact.reaction = 0;
    killed = damageActor(victim, amount, actor);
    subtractVector(&cut, &actor->position, &actor->shotSubject->position);
    createCutEffect(victim, &victim->lighting, 10, &cut, 0);
    if (!isPlayerActor(victim)) {
        displayActorHealth(victim, victim->shotTarget, 1, actorEffect(victim) ? 1 : 0);
    } else if (onlineSessionActive() && victim->shotTarget && isPlayerActor(victim->shotTarget)) {
        displayActorHealth(victim, victim->shotTarget, 1, actorEffect(victim) ? 1 : 0);
    }
}

void em08Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x4000000;
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->flags |= 0x4020a0;
        actor->combatFlags |= 0x30040;
        startActorDrop(actor);
        // The holder can run later in the same update.
        if (!holder->phase) {
            ++actor->phase;
            break;
        }
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 0);
        actor->attack.holdTime = 0;
        actor->phase = 2;
        break;
    case 2:
        if (actor->lighting.frame == 30)
            spawnMaterialEffect(actor, &actor->position);
        if (stepActorDrop(actor, 9, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~32;
            actor->combatFlags &= ~0x30040;
            actor->lighting.motionFlags &= ~1;
            actor->stateFlags = 0x801000;
            actor->impact.downAnimation = 41;
            actor->impact.getUpAnimation = 42;
            actor->impact.knockedDown = 1;
            actor->impact.drift = 0;
            actor->enemyDelay = 30;
            actor->phaseFrame = 0;
            actor->lighting.motionFlags |= 0x100;
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 2.4783676f);
            releaseHorizontalAnchors(actor);
            playActorAnimation(actor, actor->impact.downAnimation, 0);
            ++actor->phase;
        }
        break;
    case 3:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    case 20:
        actor->flags &= ~32;
        actor->combatFlags &= ~0x30040;
        releaseHorizontalAnchors(actor);
        finishActorAction(actor, 59);
    }
}
