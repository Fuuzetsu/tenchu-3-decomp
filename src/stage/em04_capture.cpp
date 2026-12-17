#include "actor_events.h"
#include "controller.h"
#include "damage_contact.h"
#include "em04_actions.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void em04CaptureHit(Actor *actor, unsigned *value)
{
    int *hit = (int *)value;
    Actor *enemy;
    float force;
    actor->damage = (float)*hit;
    actor->damageFlags = 0;
    enemy = actor->shotSubject;
    force = protectedDamage(enemy, actor);
    enemy->impact.reaction = 0;
    if (isPlayerActor(actor))
        force *= 0.5f;
    damageActor(enemy, force, actor);
    if (!isPlayerActor(enemy)) {
        displayActorHealth(enemy, actor, 1, actorEffect(actor) ? 1 : 0);
    } else if (onlineSessionActive() && isPlayerActor(actor)) {
        displayActorHealth(enemy, actor, 1, actorEffect(actor) ? 1 : 0);
    }
}

void em04Capture(Actor *actor)
{
    Actor *target = 0;
    target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        endAttack(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 87, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[15]);
        if (actor->lighting.frame < 180 && target->action != 39) {
            actor->phase = 100;
            break;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        target->cameraMode = 0;
        unpairActors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        releaseActorAnchors(actor);
        finishActorAction(actor, 69);
    }
}

void em04CaptureVictim(Actor *actor)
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
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 45;
        actor->lighting.motionFlags |= 0x101;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 88, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->phase == 1 && holder->action != 38 && actor->health > 1) {
            actor->phase = 100;
            break;
        }
        if (actor->lighting.frame == 153)
            spawnMaterialEffect(actor, &actor->position);
        if (!stepActorDrop(actor, 10, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 43;
        actor->impact.getUpAnimation = 44;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 0;
        releaseActorAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 3:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    case 100:
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        releaseActorAnchors(actor);
        resetActorAction(actor, 4, 4);
    }
}
