#include "bs01_actions.h"
#include "camera_control.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

#define SHOW_CAPTURE_DAMAGE()                                            \
    if (!isPlayerActor(target)) {                                       \
        displayActorHealth(target, actor, 1, actorEffect(actor) ? 1 : 0);\
    } else if (onlineSessionActive() && isPlayerActor(actor)) {         \
        displayActorHealth(target, actor, 1, actorEffect(actor) ? 1 : 0);\
    }

void bs01CaptureFinish(Actor *actor, float damage)
{
    Actor *target = actor->shotSubject;
    actor->damage = damage;
    actor->damageFlags = 0;
    shakeCamera(-1, 2, 0, &actor->stagePosition);
    damageActor(target, damage, actor);
    SHOW_CAPTURE_DAMAGE()
}

void bs01CaptureHit(Actor *actor)
{
    float amount;
    Actor *target;
    actor->damage = 1;
    actor->damageFlags = 0;
    target = actor->shotSubject;
    amount = protectedDamage(target, actor);
    target->impact.reaction = 0;
    damageActor(target, amount, actor);
    playActorVoice(target, randomInt() & 1 ? 8 : 9);
    SHOW_CAPTURE_DAMAGE()
}

void bs01Capture(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->flags &= ~0x400;
        actor->cameraMode = 49;
        actor->shotId = 32;
        endAttack(actor);
        releaseHorizontalAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 86, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[13]);
        if (actor->lighting.frame == 201)
            bs01CaptureFinish(actor, 15);
        if (target->action != 39)
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        unpairActors(actor);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        releaseHorizontalAnchors(actor);
        finishActorAction(actor, 59);
    }
}

#define START_KNOCKDOWN()                       \
    actor->stateFlags = 0x801000;               \
    actor->impact.downAnimation = 41;           \
    actor->impact.getUpAnimation = 42;          \
    actor->impact.knockedDown = 1;              \
    actor->impact.drift = 0;                    \
    actor->impact.delay = 0;                    \
    actor->enemyDelay = 0

#define RECOVER()                               \
    switch (actor->type->character) {           \
    case 0: case 1: case 2:                    \
        playerKnockdown(actor);                \
        break;                                 \
    default:                                   \
        enemyKnockdown(actor);                 \
    }

#define ESCAPE_HOLD()                                                     \
    actor->cameraMode = 0;                                                \
    actor->flags &= ~0x2000100;                                           \
    actor->stateFlags = 0x1200;                                           \
    actor->combatFlags &= ~64;                                            \
    actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f); \
    applyHitReaction(actor, actor->grabPartner, 0x8f0002);                 \
    actor->updateAction(actor)

void bs01CaptureVictim(Actor *actor)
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
        actor->flags &= ~0x400;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 35;
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        pairActors(holder, actor);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 87, 7);
        ++actor->phase;
        break;
    case 2:
        if (holder->phase == 1 && holder->action != 38) {
            actor->phase = 100;
            break;
        }
        if (actor->lighting.frame >= 220)
            ++actor->phase;
    case 3:
        if (actor->lighting.frame == 263)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->cameraMode = 0;
        START_KNOCKDOWN();
        releaseActorAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 1.5707964f);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->phaseFrame = 0;
        actor->phase = 4;
    case 4:
        RECOVER();
        break;
    case 100:
        ESCAPE_HOLD();
    }
}

void bs01ThrowImpact(Actor *actor, float damage)
{
    Actor *holder = actor->grabPartner;
    shakeCamera(-1, 2, 0, &actor->stagePosition);
    damageActor(actor, damage, holder);
}

void bs01Throw(Actor *actor)
{
    Actor *target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->cameraMode = 49;
        actor->shotId = 32;
        endAttack(actor);
        releaseHorizontalAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 89, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[14]);
        if (target->action != 53)
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        unpairActors(actor);
        target->cameraMode = 0;
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -3.1415927f);
        actor->lighting.motionFlags |= 0x300;
        releaseActorAnchors(actor);
        finishActorAction(actor, 77);
    }
}

void bs01Thrown(Actor *actor)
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
        actor->preAction = actor->postAction = idleActor;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 36;
        actor->lighting.motionFlags |= 0x101;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 90, 7);
        ++actor->phase;
        break;
    case 2:
        // The original tests the same phase twice. A stable holder
        // cannot satisfy both comparisons and reach the escape path.
        if (holder->phase > 1 && holder->action != 52 && holder->phase == 1) {
            actor->phase = 100;
            break;
        }
        if (actor->lighting.frame == 86)
            bs01ThrowImpact(actor, 20);
        if (actor->lighting.frame == 83)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        START_KNOCKDOWN();
        releaseActorAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -3.1415927f);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 3:
        RECOVER();
        break;
    case 100:
        ESCAPE_HOLD();
    }
}

void bs01GrabDamage(Actor *actor, float damage)
{
    Actor *holder = actor->grabPartner;
    damageActor(actor, damage, holder);
    if (!isPlayerActor(actor)) {
        displayActorHealth(actor, holder, 1, actorEffect(actor) ? 1 : 0);
    } else if (onlineSessionActive() && holder && isPlayerActor(holder)) {
        displayActorHealth(actor, holder, 1, actorEffect(actor) ? 1 : 0);
    }
}

void bs01Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 0x2020;
        actor->flags &= ~0x400;
        endAttack(actor);
        releaseHorizontalAnchors(actor);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[12]);
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->phase = 100;
    case 100:
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~0x2020;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 0.5235988f);
        actor->lighting.motionFlags |= 0x300;
        releaseHorizontalAnchors(actor);
        finishActorAction(actor, 59);
    }
}

void bs01Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4800200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        pairActors(holder, actor);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 7);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame == 48)
            bs01GrabDamage(actor, 5);
        if (actor->lighting.frame == 82)
            bs01GrabDamage(actor, 10);
        if (actor->lighting.frame == 85)
            spawnMaterialEffect(actor, &actor->position);
        if (!stepActorDrop(actor, 8, 0.2f))
            break;
        finishActorDrop(actor);
        ++actor->phase;
    case 3:
        START_KNOCKDOWN();
        releaseHorizontalAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -1.3439035f);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 4:
        RECOVER();
    }
}
