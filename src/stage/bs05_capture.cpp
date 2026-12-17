#include "bs05_actions.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void bs05CaptureHit(Actor *actor, unsigned *value)
{
    int *hit = (int *)value;
    Actor *enemy;
    float force;
    actor->damage = (float)*hit;
    actor->damageFlags = 0;
    enemy = actor->shotSubject;
    force = protectedDamage(enemy, actor);
    enemy->impact.reaction = 0;
    damageActor(enemy, force, actor);
    if (!isPlayerActor(enemy)) {
        displayActorHealth(enemy, actor, 1, actorEffect(actor) ? 1 : 0);
    } else if (onlineSessionActive() && isPlayerActor(actor)) {
        displayActorHealth(enemy, actor, 1, actorEffect(actor) ? 1 : 0);
    }
}

void bs05Capture(Actor *actor)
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
        playActorAnimation(actor, 195, 8);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[15]);
        if (target->action != 39) {
            actor->phase = 100;
            break;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 1.2217305f);
        actor->lighting.motionFlags |= 0x300;
        setAttachmentVisibility(&actor->lighting, 0, 0);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
        break;
    case 100:
        releaseActorAnchors(actor);
        playActorAnimation(actor, 194, 8);
        ++actor->phase;
    case 101:
        if (!(actor->flags & AnimationEnded))
            break;
        setAttachmentVisibility(&actor->lighting, 0, 0);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        actor->lighting.motionFlags |= 0x101;
        finishActorAction(actor, 52);
    }
}

void bs05CaptureVictim(Actor *actor)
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
        actor->shotId = 46;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        actor->flags &= ~AnchorsSet;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 196, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->lighting.frame < 430) {
            if (holder->phase == 1 && holder->action != 38) {
                actor->phase = 100;
                break;
            }
        } else {
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame == 447)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->cameraMode = 0;
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 43;
        actor->impact.getUpAnimation = 44;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 0;
        releaseActorAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -2.792527f);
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
