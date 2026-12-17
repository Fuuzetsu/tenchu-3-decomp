#include "actor_events.h"
#include "bs11_actions.h"
#include "camera_control.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void bs11Throw(Actor *actor)
{
    Actor *target = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        actor->stateFlags = 64;
        actor->combatFlags |= 64;
        actor->flags |= 32;
        target = actor->shotSubject;
        setAttachmentVisibility(&actor->lighting, 1, 0);
        copyVector(&actor->lighting.position, &actor->position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 85, 0);
        endAttack(actor);
        playActorSound(32, actor);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[14]);
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
    case 2:
        unpairActors(actor);
        actor->combatFlags &= ~64;
        actor->flags &= ~32;
        releaseActorAnchors(actor);
        finishActorAction(actor, 12);
    }
}

#define BS11_DOWN()                          \
    actor->stateFlags = 0x801000;           \
    actor->impact.downAnimation = 41;       \
    actor->impact.getUpAnimation = 42;      \
    actor->impact.knockedDown = 1;          \
    actor->impact.drift = 0;                \
    actor->impact.delay = 0;                \
    actor->enemyDelay = 0

#define BS11_LAND(turn)                                             \
    releaseActorAnchors(actor);                                        \
    actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, turn); \
    playActorAnimation(actor, actor->impact.downAnimation, 0);          \
    actor->phaseFrame = 0;                                             \
    ++actor->phase

#define BS11_KNOCKDOWN()                        \
    switch (actor->type->character) {           \
    case 0: case 1: case 2:                    \
        playerKnockdown(actor);                \
        break;                                 \
    default:                                   \
        enemyKnockdown(actor);                 \
    }

void bs11Thrown(Actor *actor)
{
    Actor *attacker = actor->shotTarget;
    Vec4 joint;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->flags &= ~0x40000;
        actor->stateFlags = 0x880200;
        actor->flags |= 32;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        actor->preAction = idleActor;
        actor->postAction = idleActor;
        setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
        actor->flags &= ~ActorLanded;
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 33;
        actor->flags |= 0x100;
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        pairActors(attacker, actor);
        copyVector(&actor->lighting.position, &attacker->lighting.position);
        actor->lighting.rotation.y = turnHeading(attacker->rotation.y, 0);
        actor->viewHeading = turnHeading(attacker->rotation.y, 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 86, 0);
        ++actor->phase;
        break;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        playSharedAnimation(actor, 87, 0);
        startActorDrop(actor);
        actor->cameraMode = 0;
        ++actor->phase;
    case 3:
        if (stepActorDrop(actor, 10, 0.2f)) {
            finishActorDrop(actor);
            shakeCamera(-1, 2, 0, &actor->stagePosition);
            damageActor(actor, 30, attacker);
            playActorSound(8, actor);
            playActorVoice(actor, 9);
            actor->lighting.motionFlags |= 1;
            releaseActorAnchors(actor);
            jointPosition(&joint, &actor->lighting, 1);
            actor->lighting.position.x = FLOAT_COMPONENT(joint.x);
            actor->lighting.position.z = FLOAT_COMPONENT(joint.z);
            playSharedAnimation(actor, 88, 0);
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stateFlags = 0x801000;
            ++actor->phase;
        }
        break;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        BS11_DOWN();
        actor->knockdownTime = 120;
        BS11_LAND(-1.3439035f);
        break;
    case 5:
        BS11_KNOCKDOWN();
    }
}

// bs11Held pairs the two actors in reverse order, so the victim
// occupies shotTarget for the duration of the two hits.
void bs11GrabDamage(Actor *actor, int damage)
{
    Actor *other = actor->shotSubject;
    Actor *enemy = actor->shotTarget;
    float amount;
    actor->damage = (float)damage;
    actor->damageFlags = 0x10000;
    amount = protectedDamage(enemy, actor);
    enemy->impact.reaction = 0;
    damageActor(enemy, amount, actor);
}

void bs11Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->cameraMode = 0;
        endAttack(actor);
        releaseActorAnchors(actor);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame == 46) {
            shakeCamera(-1, 0, 0, &actor->stagePosition);
            bs11GrabDamage(actor, 10);
            playActorSound(0xd08, actor);
            playActorSound(32, actor);
            if (isPlayerActor(target))
                vibrate(target->playerIndex, 1, 60, 5);
        }
        if (actor->lighting.frame == 152) {
            shakeCamera(-1, 2, 0, &actor->stagePosition);
            bs11GrabDamage(actor, 20);
            playActorSound(0xd09, actor);
            playActorSound(28, actor);
            if (isPlayerActor(target))
                vibrate(target->playerIndex, 1, 110, 15);
            ++actor->phase;
        }
    case 2:
        playFrameEvents(actor, actor->type->eventLists[13]);
        target = actor->grabPartner;
        if (grabTargetReleased(actor, target))
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        releaseActorAnchors(actor);
        actor->combatFlags &= ~0x30040;
        finishActorAction(actor, 59);
    }
}

void bs11Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4800000;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 0;
        endAttack(actor);
        pairActors(actor, holder);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame == 45)
            spawnMaterialEffect(actor, &actor->position);
        if (actor->lighting.frame == 153)
            spawnMaterialEffect(actor, &actor->position);
        if (actor->flags & AnimationEnded) {
            unpairActors(actor);
            actor->flags &= ~ActorInEvent;
            ++actor->phase;
            break;
        }
        if (grabHolderReleased(actor, holder))
            actor->phase = 13;
        break;
    case 3:
        ++actor->phase;
        break;
    case 4:
        ++actor->phase;
    case 5:
        ++actor->phase;
    case 6:
        if (!(actor->flags & AnimationEnded))
            break;
        BS11_DOWN();
        BS11_LAND(3.1415927f);
    case 7:
        BS11_KNOCKDOWN();
        break;
    case 13:
        reattachActor(actor);
        actor->stateFlags = 0x1200;
        actor->flags &= ~0x2000100;
        actor->combatFlags &= ~64;
        actor->cameraMode = 10;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0002);
        actor->updateAction(actor);
    }
}
