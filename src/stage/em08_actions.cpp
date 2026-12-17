#include "attack_target.h"
#include "em08_actions.h"
#include "enemy_behavior.h"
#include "item_actions.h"
#include "item_use.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION AttackWindow em08Windows[] = {{21, 27, 2}, {21, 27, 2}, {255, 0, 2}};

void em08Slide(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= AnchorsSet;
        playActorAnimation(actor, 0, 0);
        setJointAnchors(actor);
        actor->slideSpeed = 8;
        actor->attack.animation = 115;
        actor->attack.startBlend = 0;
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        break;
    case 1:
        if (actor->lighting.frame >= 8 && actor->lighting.frame <= 60) {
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

void em08Whirl(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->lighting.motionFlags &= ~1;
        playActorAnimation(actor, 124, 8);
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 125, 0);
        actor->damage = 5;
        actor->impactTime = 5;
        setAttachmentVisibility(&actor->lighting, 1, 1);
        actor->slideSpeed = gameFlags & Timing50Hz ? 4.8f : 4.0f;
        ++actor->phase;
    case 2:
        if (!(actor->lighting.frame % 10))
            playActorSound(62, actor);
        if (!(actor->attack.timer % 8))
            beginAttack(actor, actor->damage, 0, 0x10000, actor->impactTime);
        turnTowardTargetAtRate(actor, 0.1f);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->attack.timer++ < 120)
            break;
        setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
        playActorAnimation(actor, 126, 0);
        ++actor->phase;
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 50);
    }
}

void em08Volley(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 6;
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        playActorAnimation(actor, 118, 8);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[11]);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 119, 0);
        ++actor->phase;
    case 2:
        if (!isPlayerActor(actor))
            turnTowardTargetAtRate(actor, 0.1f);
        else
            turnTowardStick(actor, 0.02792527f);
        if (!(actor->attack.timer % 10)) {
            fireEm08Shot(actor, 15);
            fireEm08Shot(actor, 19);
        }
        if (actor->attack.timer++ < 45)
            break;
        ++actor->phase;
    case 3:
        playActorAnimation(actor, 117, 8);
        ++actor->phase;
    case 4:
        if (actor->attack.step++ < 20)
            break;
        if (actor->phaseFrame++ < 2) {
            actor->attack.timer = 0;
            actor->attack.step = 0;
            actor->phase = 1;
            break;
        }
        playActorAnimation(actor, 120, 0);
        ++actor->phase;
    case 5:
        if (actor->lighting.frame == 18)
            playActorSound(3203, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 52);
    }
}

void em08Throw(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->lighting.motionFlags = 1;
        playActorAnimation(actor, 121, 8);
        ++actor->phase;
    case 1:
        actor->interactionItem = spawnItem(actor, 9, 0);
        if (actor->interactionItem)
            actor->interactionItem->joint = 10;
        ++actor->phase;
    case 2:
        turnTowardTargetAtRate(actor, 0.1f);
        if (actor->lighting.frame > 35) {
            releaseHeldItem(actor->interactionItem);
            playActorSound(3205, actor);
            actor->interactionItem = 0;
            ++actor->phase;
        }
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        if (actor->attack.step++ < 40)
            break;
        if (actor->phaseFrame++ < 1) {
            playActorAnimation(actor, 122, 8);
            actor->attack.timer = 0;
            actor->attack.step = 0;
            actor->phase = 1;
            break;
        }
        playActorAnimation(actor, 123, 0);
        ++actor->phase;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        actor->lighting.motionFlags &= ~1;
        finishActorAction(actor, 51);
    }
}

// The three swings use the same clip and event list. Only the input
// reader and timing window change between swings.
void em08Third(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 116;
        actor->attack.nextInput = idleActor;
        actor->attack.nextPhase = 3;
        actor->attack.followup = ChainContinue;
        actor->attack.nextWindow = &em08Windows[2];
    }
}

void em08Second(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 116;
        actor->attack.readInput = idleActor;
        actor->attack.nextInput = em08Third;
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.nextWindow = &em08Windows[1];
    }
}

void em08Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
        actor->attack.readInput = em08Second;
        actor->attack.nextWindow = em08Windows;
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.blend = 0;
        actor->events = actor->type->eventLists[8];
        actor->slideSpeed = 15;
        if (!isPlayerActor(actor))
            actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        break;
    case 2:
        actor->events = actor->type->eventLists[8];
        break;
    case 3:
        actor->events = actor->type->eventLists[8];
    }
    if (actor->lighting.frame >= 9 && actor->lighting.frame <= 14)
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void em08Pickup(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        setActorBehavior(actor, 5);
        playActorAnimation(actor, 50, 0);
        ++actor->phase;
    case 1:
        playActorSound(21, actor);
        collectWorldItem(actor, actor->interactionItem);
        retireHeldItem(actor);
        ++actor->phase;
        actor->enemyDelay = gameFlags & Timing50Hz ? 16 : 20;
        break;
    case 2:
        if (actor->enemyDelay-- < 0) {
            actor->flags &= ~32;
            if (actor->buttons & LeftTrigger) {
                playActorAnimation(actor, 135, 4);
                setActorAction(actor, 16);
            } else {
                finishActorAction(actor, 45);
            }
        }
    }
}

void selectEm08Attack(Actor *actor)
{
    if ((actor->buttons & RightTrigger) && useDirectionalAttack(actor)) {
        actor->updateAction = em08Volley;
        em08Volley(actor);
    } else {
        actor->updateAction = em08Combo;
        em08Combo(actor);
    }
}
