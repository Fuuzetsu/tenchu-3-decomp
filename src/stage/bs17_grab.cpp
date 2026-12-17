#include "bs16_actions.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "screen.h"
#include "stealth.h"

void damageShotSubject(Actor *actor, unsigned *value)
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
}

void bs17Capture(Actor *actor)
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
        releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 191, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[16]);
        if (target->action != 39)
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        unpairActors(actor);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}

#define BS17_FALL()                                                        \
    actor->cameraMode = 0;                                                 \
    actor->stateFlags = 0x801000;                                          \
    actor->impact.downAnimation = 41;                                      \
    actor->impact.getUpAnimation = 42;                                     \
    actor->impact.knockedDown = 1;                                         \
    actor->impact.drift = 0;                                               \
    actor->impact.delay = 0;                                               \
    actor->enemyDelay = 0;                                                 \
    releaseActorAnchors(actor);                                            \
    actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f); \
    playActorAnimation(actor, actor->impact.downAnimation, 0);             \
    actor->phaseFrame = 0;                                                 \
    ++actor->phase

#define BS17_RECOVERY()                                \
    switch (actor->type->character) {                  \
    case 0: case 1: case 2:                           \
        playerKnockdown(actor);                       \
        break;                                        \
    default:                                          \
        enemyKnockdown(actor);                        \
    }

void bs17CaptureVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 49;
        actor->shotId = 38;
        actor->stateFlags = 64;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 192, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->phase == 1 && holder->action != 38) {
            actor->phase = 100;
            break;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        BS17_FALL();
    case 3:
        BS17_RECOVERY();
        break;
    case 100:
        actor->cameraMode = 0;
        actor->flags &= ~0x2000100;
        actor->stateFlags = 0x1200;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0004);
        actor->updateAction(actor);
    }
}

void damageGrabTarget(Actor *actor, float damage)
{
    Actor *target = actor->grabPartner;
    damageActor(target, damage, actor);
}

void bs17Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 0x2020;
        actor->attack.timer = 0;
        endAttack(actor);
        releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 193, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[12]);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 194, 8);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[13]);
        if (!(actor->attack.timer % 30))
            damageGrabTarget(actor, 10);
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        playActorAnimation(actor, 195, 8);
        ++actor->phase;
    case 3:
        playFrameEvents(actor, actor->type->eventLists[14]);
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->phase = 100;
    case 100:
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~0x2020;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}

void bs17Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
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
        actor->shotId = 40;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 196, 8);
        ++actor->phase;
        break;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        playSharedAnimation(actor, 197, 0);
        ++actor->phase;
    case 3:
        if (holder->phase < 3)
            break;
        ++actor->phase;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        playSharedAnimation(actor, 198, 0);
        ++actor->phase;
    case 5:
        if (actor->lighting.frame == 39)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        BS17_FALL();
    case 6:
        BS17_RECOVERY();
    }
}
