#include "actor_events.h"
#include "combo.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void em05Slide(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= AnchorsSet;
        playActorAnimation(actor, 0, 0);
        setJointAnchors(actor);
        actor->slideSpeed = 6;
        actor->attack.animation = 115;
        actor->attack.startBlend = 0;
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        break;
    case 1:
        if (actor->lighting.frame >= 47 && actor->lighting.frame <= 70) {
            actor->slideSpeed -= 0.1f;
            if (0.0f > actor->slideSpeed)
                actor->slideSpeed = FLOAT_COMPONENT(0.0f);
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        }
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->flags &= ~0x50;
        releaseActorAnchors(actor);
    }
}

void em05Grab(Actor *actor)
{
    Actor *target = 0;
    target = actor->grabPartner;
    if (actor->phase && actor->phase < 3 && grabTargetReleased(actor, target))
        actor->phase = 3;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x4000000;
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->flags |= 32;
        actor->flags &= ~0x400;
        actor->combatFlags |= 0x30040;
        playActorAnimation(actor, 189, 6);
        actor->attack.holdTime = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame == 50)
            em05GrabHit(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 190, 6);
        ++actor->phase;
    case 2:
        if (actor->lighting.frame == 28)
            em05GrabHit(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        if (actor->attack.holdTime++ < 2) {
            actor->lighting.motionFlags &= ~4;
            --actor->phase;
            break;
        }
        ++actor->phase;
    case 3:
        playActorAnimation(actor, 191, 6);
        ++actor->phase;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->flags &= ~32;
        actor->combatFlags &= ~0x30040;
        finishActorAction(actor, 59);
    }
}

void em05GrabHit(Actor *actor)
{
    float amount;
    int killed = 0;
    Actor *victim;
    Vec4 cut;
    actor->damage = 10;
    actor->damageFlags = 0;
    victim = actor->shotSubject;
    amount = protectedDamage(victim, actor);
    victim->impact.reaction = 0;
    killed = damageActor(victim, amount, actor);
    subtractVector(&cut, &actor->position, &actor->shotSubject->position);
    createCutEffect(victim, &victim->lighting, 10, &cut, 0);
    playActorSound(3, actor);
}

void em05Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    if (actor->phase && actor->phase < 3 && actor->health >= 1 && grabHolderReleased(actor, holder))
        actor->phase = 20;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x4000000;
        setActorBehavior(actor, 6);
        actor->flags |= 0x4020a0;
        actor->combatFlags |= 0x30040;
        actor->attack.holdTime = 0;
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 0;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 192, 6);
        ++actor->phase;
        break;
    case 2:
        if (!stepAirAnimation(actor, 7, 0.2f))
            break;
        playSharedAnimation(actor, 193, 6);
        ++actor->phase;
    case 3:
        if (!stepAirAnimation(actor, 7, 0.2f))
            break;
        if (actor->attack.holdTime++ < 2) {
            actor->lighting.motionFlags &= ~4;
            --actor->phase;
            break;
        }
        ++actor->phase;
    case 4:
        playSharedAnimation(actor, 194, 6);
        ++actor->phase;
    case 5:
        if (actor->lighting.frame == 50)
            spawnMaterialEffect(actor, &actor->position);
        if (stepAirAnimation(actor, 7, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~0x400020;
            actor->combatFlags &= ~0x30040;
            actor->stateFlags = 0x801000;
            actor->impact.downAnimation = 41;
            actor->impact.getUpAnimation = 42;
            actor->impact.knockedDown = 1;
            actor->impact.drift = 0;
            actor->enemyDelay = 30;
            actor->phaseFrame = 0;
            actor->lighting.motionFlags |= 0x100;
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 2.792527f);
            releaseActorAnchors(actor);
            playActorAnimation(actor, actor->impact.downAnimation, 0);
            ++actor->phase;
        }
        break;
    case 6:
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
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}
