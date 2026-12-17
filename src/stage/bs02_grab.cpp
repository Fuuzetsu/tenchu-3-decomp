#include "bs02_actions.h"
#include "camera_control.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "knockback.h"
#include "stealth.h"

void bs02Grab(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->flags &= ~0x400;
        playActorAnimation(actor, 193, 6);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame > 250) {
            playActorVoice(actor, 19);
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~0x30040;
            finishActorAction(actor, 59);
        }
    }
}

// Each hit can kill before the pair is released. The contact owner
// for damage and the actor used by the health display are read separately.
#define GRAB_HIT(points)                                                   \
    float damage;                                                          \
    holder->damageFlags = 0;                                               \
    holder->damage = points;                                               \
    damage = protectedDamage(actor, holder);                                \
    shakeCamera(-1, 1, 0, &actor->lighting.position);                       \
    if (isPlayerActor(actor))                                              \
        vibrate(actor->playerIndex, 1, 100, 30);                           \
    if (damageActor(actor, damage, holder)) {                               \
        actor->flags |= 0x400000;                                         \
        setActorAction(actor, 23);                                         \
        break;                                                             \
    }                                                                      \
    if (!isPlayerActor(actor)) {                                           \
        displayActorHealth(actor, actor->grabPartner, 1, actorEffect(actor) ? 1 : 0); \
    } else if (onlineSessionActive() && actor->grabPartner && isPlayerActor(actor->grabPartner)) { \
        displayActorHealth(actor, actor->grabPartner, 1, actorEffect(actor) ? 1 : 0); \
    }

void bs02Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        break;
    case 1:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x4000200;
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->lighting.rotation.y, 0);
        actor->viewHeading = turnHeading(holder->lighting.rotation.y, 3.1415927f);
        actor->flags |= 0x20a0;
        setActorAnchors(actor, 0);
        actor->lighting.motionFlags |= 0x100;
        playSharedAnimation(actor, 194, 6);
        actor->flags |= 0x100;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        pairActors(holder, actor);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 22) {
            playActorSound(67, actor);
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= 48) {
            playActorSound(3157, actor);
            playActorSound(32, actor);
            ++actor->phase;
        }
    case 4:
        if (actor->lighting.frame >= 51) {
            GRAB_HIT(3);
            ++actor->phase;
        }
        break;
    case 5:
        if (actor->lighting.frame >= 80) {
            playActorSound(3158, actor);
            playActorSound(32, actor);
            ++actor->phase;
        }
    case 6:
        if (actor->lighting.frame >= 85) {
            GRAB_HIT(3);
            ++actor->phase;
        }
        break;
    case 7:
        if (actor->lighting.frame >= 110) {
            playActorSound(3159, actor);
            playActorSound(32, actor);
            ++actor->phase;
        }
    case 8:
        if (actor->lighting.frame >= 116) {
            GRAB_HIT(10);
            unpairActors(actor);
            ++actor->phase;
        }
    case 9:
        if (actor->flags & AnimationEnded) {
            beginKnockback(actor, &actor->impact);
            actor->speedDecay = -2.8f;
            actor->dropSpeed = 4;
            actor->dropAcceleration = 0.012f;
            actor->enemyDelay = 0;
            actor->knockdownTime = 150;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            actor->lighting.motionFlags |= 0x100;
            playActorAnimation(actor, 187, 0);
            actor->impact.landing = landFrontHit;
            actor->impact.landingPhase = 0;
            ++actor->phase;
        }
        break;
    case 10:
        actor->impact.landing(actor);
    }
}

void bs02HeavyAttack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x300;
        actor->combatFlags |= InhibitPatrolAction;
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 122, 6);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[14]);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 123, 8);
        actor->lighting.motionFlags |= 1;
        actor->flags |= 0x40000;
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->flags &= ~ActorLanded;
        actor->dropSpeed = 0.77f;
        ++actor->phase;
    case 3:
        if (actor->flags & ActorLanded) {
            playActorAnimation(actor, 124, 0);
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x60000;
            actor->lighting.motionFlags |= 1;
            endAttack(actor);
            ++actor->phase;
            break;
        }
        actor->movement.y += actor->dropSpeed;
        actor->dropSpeed += 0.2f;
        break;
    case 4:
        playFrameEvents(actor, bs02Impact);
        if (actor->flags & AnimationEnded) {
            releaseHorizontalAnchors(actor);
            actor->lighting.renderFlags &= ~0x60000;
            finishActorAction(actor, 12);
            actor->lighting.motionFlags &= ~1;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void bs02DrainHit(Actor *actor, int points, int cut)
{
    Vec4 direction = {0, -1, 0, 1};
    float amount;
    int displaySlot;
    Actor *captor = actor->shotTarget;
    Actor *target = actor->shotSubject;
    actor->damage = (float)points;
    actor->damageFlags = 0x10000;
    amount = protectedDamage(target, actor);
    target->impact.reaction = 0;
    damageActor(target, amount, actor);
    if (isPlayerActor(target) || isPlayerActor(captor)) {
        vibrate(target->playerIndex, 1, 100, 5);
        if (!isPlayerActor(captor)) {
            captor->previousHealth = captor->health;
            displaySlot = target->playerIndex ? 1 : 0;
            queueHealthDisplay(displaySlot, captor, 1, actorEffect(captor) ? 1 : 0);
        } else {
            target->previousHealth = target->health;
            displaySlot = captor->playerIndex ? 1 : 0;
            queueHealthDisplay(displaySlot, target, 1, actorEffect(target) ? 1 : 0);
        }
    }
    if (cut)
        createCutEffect(target, &target->lighting, 11, &direction, 0);
}

void bs02RestoreHealth(Actor *actor, int points)
{
    Actor *attacker = actor->shotTarget;
    Actor *hud = actor->shotTarget;
    attacker->health += points;
    if (attacker->health >= attacker->maxHealth)
        attacker->health = attacker->maxHealth;
    if (isPlayerActor(hud)) {
        healthBeforeChange[hud->playerIndex] = hud->previousHealth;
        healthAfterChange[hud->playerIndex] = hud->health;
    }
}

void bs02Throw(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 49;
        actor->shotId = 31;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 6);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame > 405) {
            unpairActors(actor);
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            target->cameraMode = 10;
            actor->combatFlags &= ~0x30040;
            finishActorAction(actor, 59);
        }
    }
}

void bs02Thrown(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        break;
    case 1:
        setActorBehavior(actor, 6);
        actor->cameraMode = 49;
        actor->shotId = 31;
        pairActors(actor->grabPartner, actor);
        actor->stateFlags = 0x4000200;
        copyVector(&actor->lighting.position, &actor->grabPartner->lighting.position);
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 0);
        actor->viewHeading = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        actor->flags |= 0x20a0;
        actor->combatFlags |= 0x30040;
        setActorAnchors(actor, 0);
        actor->lighting.motionFlags |= 0x100;
        playSharedAnimation(actor, 190, 6);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 149) {
            bs02DrainHit(actor, 5, 0);
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= 271) {
            bs02DrainHit(actor, 5, 0);
            bs02RestoreHealth(actor, 5);
            ++actor->phase;
        }
    case 4:
        if (actor->lighting.frame >= 300) {
            bs02DrainHit(actor, 5, 0);
            bs02RestoreHealth(actor, 5);
            ++actor->phase;
        }
    case 5:
        if (actor->lighting.frame >= 345) {
            if (!(actor->lighting.frame % 3)) {
                bs02DrainHit(actor, 1, 0);
                bs02RestoreHealth(actor, 1);
            }
            if (actor->lighting.frame >= 374)
                ++actor->phase;
        }
    case 6:
        playFrameEvents(actor->grabPartner, actor->grabPartner->type->eventLists[15]);
        if (grabHolderReleased(actor, actor->grabPartner))
            actor->phase = 50;
        if (!(actor->flags & AnimationEnded))
            break;
        bs02DrainHit(actor, 10, 0);
        playSharedAnimation(actor, 191, 0);
        actor->flags |= 0x40000;
        actor->flags &= ~ActorLanded;
        actor->dropSpeed = 1.77f;
        ++actor->phase;
    case 7:
        if (actor->flags & ActorLanded) {
            spawnMaterialEffect(actor, &actor->position);
            playActorSound(8, actor);
            playSharedAnimation(actor, 192, 0);
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x60000;
            actor->lighting.motionFlags |= 1;
            ++actor->phase;
            break;
        }
        actor->movement.y += actor->dropSpeed;
        actor->dropSpeed += 0.2f;
        break;
    case 8:
        playFrameEvents(actor, bs02Impact);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 41;
        actor->impact.getUpAnimation = 42;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        releaseActorAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->knockdownTime = 60;
        actor->phaseFrame = 0;
        ++actor->phase;
    case 9:
        switch (actor->type->character) {
        case 0: case 1:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    case 50:
        actor->cameraMode = 10;
        actor->flags &= ~0x2000100;
        actor->stateFlags = 0x1200;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0002);
        actor->updateAction(actor);
    }
}
