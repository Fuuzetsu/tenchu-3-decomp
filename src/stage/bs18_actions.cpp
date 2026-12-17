#include "attack_selection.h"
#include "attack_target.h"
#include "enemy_behavior.h"
#include "gunshot.h"
#include "linkage.h"

DATA_SECTION AttackWindow bs18Windows[] = {{19, 22, 4}, {33, 37, 2}};
DATA_SECTION ActorFrameEvent bs18BlankSound[] = {
    {34, FrameSound, 0xc34, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void readBs18Guard(Actor *actor)
{
    if (!enemyMode) {
        actor->buttons = 0;
        if (actor->combatFlags & AlertStance)
            actor->buttons = randomBelow(100) < 95 ? ButtonB : 0;
    }
}

void playBs18Events(Actor *actor)
{
    switch (actor->animation) {
    case 116:
        playFrameEvents(actor, actor->type->eventLists[8]);
        break;
    case 121:
        playFrameEvents(actor, actor->type->eventLists[9]);
        break;
    case 122:
        playFrameEvents(actor, actor->type->eventLists[10]);
        break;
    case 123:
        playFrameEvents(actor, actor->type->eventLists[11]);
        break;
    case 118:
        playFrameEvents(actor, actor->type->eventLists[13]);
        break;
    case 126:
        playFrameEvents(actor, actor->type->eventLists[14]);
        break;
    case 11:
        if (actor->lighting.frame == 34)
            fireBlank(actor);
        if (actor->attackVariant >= 0)
            playFrameEvents(actor, actor->type->eventLists[16]);
        else if (actor->attackVariant < -1)
            playFrameEvents(actor, actor->type->eventLists[16]);
        else
            playFrameEvents(actor, bs18BlankSound);
    }
}

#define FINISH_BS18_ATTACK() \
    if (actor->flags & AnimationEnded) { \
        if (actor->flags & AnchorsSet) \
            releaseActorAnchors(actor); \
        finishActorAction(actor, 69); \
        setAttachmentVisibility(&actor->lighting, 1, 0); \
        actor->stateFlags &= ~0x100; \
        actor->combatFlags &= ~InhibitPatrolAction; \
        actor->flags &= ~0x30; \
    }

void bs18Special(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 0x20;
        actor->flags &= ~0x400;
        actor->combatFlags |= InhibitPatrolAction;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 118, 0);
        actor->attack.holdTime = 0;
        actor->slideSpeed = 4;
        ++actor->phase;
        break;
    case 1:
        endAttack(actor);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 30 && actor->lighting.frame <= 40)
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        playBs18Events(actor);
        FINISH_BS18_ATTACK();
    }
}

void bs18Volley(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 0x30;
        actor->combatFlags |= InhibitPatrolAction;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 121, 6);
        actor->attack.holdTime = randomBelow(5) + 1;
        ++actor->phase;
        break;
    case 1:
        turnTowardTarget(actor);
        playBs18Events(actor);
        if (actor->flags & AnimationEnded) {
            if (--actor->attack.holdTime <= 0) {
                playActorAnimation(actor, 123, 0);
                actor->lighting.motionFlags |= 1;
                ++actor->phase;
            } else {
                playActorAnimation(actor, 122, 0);
            }
        }
        break;
    case 2:
        playBs18Events(actor);
        FINISH_BS18_ATTACK();
    }
}

void bs18Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 6;
        actor->stateFlags = 0x100;
        actor->flags |= 0x30;
        actor->combatFlags |= InhibitPatrolAction;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 121, 6);
        actor->shotsLeft = 6;
        actor->phaseFrame = 1;
        actor->shotsLeft -= actor->phaseFrame;
        ++actor->phase;
        break;
    case 1:
        if ((actor->pressedButtons & ButtonX) && actor->shotsLeft > 0) {
            --actor->shotsLeft;
            ++actor->phaseFrame;
            ++actor->phase;
        }
    case 2:
        turnTowardStick(actor, 0.013962635f);
        playBs18Events(actor);
        if (actor->flags & AnimationEnded) {
            if (--actor->phaseFrame <= 0) {
                actor->cameraMode = 0;
                playActorAnimation(actor, 123, 0);
                actor->lighting.motionFlags |= 1;
                actor->phase = 3;
            } else {
                playActorAnimation(actor, 122, 0);
                actor->phase = 1;
            }
        }
        break;
    case 3:
        playBs18Events(actor);
        FINISH_BS18_ATTACK();
    }
}

void bs18SingleShot(Actor *actor)
{
    int clip;
    switch (actor->phase) {
    case 0:
        actor->combatFlags |= InhibitPatrolAction;
        if (actor->attackVariant < 0)
            clip = 11;
        else
            clip = 126;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, clip, 6);
        actor->attack.holdTime = 0;
        ++actor->phase;
        break;
    case 1:
        endAttack(actor);
        ++actor->phase;
        break;
    case 2:
        playBs18Events(actor);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->combatFlags &= ~InhibitPatrolAction;
            actor->attackVariant = 0;
        }
    }
}

#define BS18_CHAIN(clip, reader, windowPtr, list) \
    actor->attack.animation = clip; \
    actor->attack.readInput = reader; \
    actor->attack.nextWindow = windowPtr; \
    actor->attack.window = windowPtr; \
    actor->attack.counters[3] = 0; \
    actor->attack.counters[2] = 0; \
    actor->attack.counters[1] = 0; \
    actor->attack.counters[0] = 0; \
    actor->attack.delay = 0; \
    actor->attack.autoAim = 1; \
    actor->attack.holdTime = 0; \
    actor->attack.hitPlayer = 0; \
    actor->attack.blend = 6; \
    actor->attack.followup = ChainContinue; \
    actor->events = actor->type->eventLists[list]

void bs18Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BS18_CHAIN(126, pollChainButtons, bs18Windows, 14);
        break;
    case 2:
        actor->events = actor->type->eventLists[8];
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void bs18Attack59(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BS18_CHAIN(116, readChainButtons, &bs18Windows[1], 8);
        actor->slideSpeed = 12;
        break;
    case 1:
        if (actor->lighting.frame >= 30 && actor->lighting.frame <= 45) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.92f;
        }
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}
