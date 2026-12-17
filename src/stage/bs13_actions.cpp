#include "attack_target.h"
#include "bs13_actions.h"
#include "enemy_behavior.h"
#include "linkage.h"

DATA_SECTION AttackWindow bs19ComboWindow = {68, 78, 2};

void playBs13Events(Actor *actor)
{
    switch (actor->animation) {
    case 116:
        playFrameEvents(actor, actor->type->eventLists[8]);
        break;
    case 117:
        playFrameEvents(actor, actor->type->eventLists[9]);
        break;
    case 118:
        playFrameEvents(actor, actor->type->eventLists[10]);
    }
}

void readBs19Guard(Actor *actor)
{
    if (!enemyMode) {
        actor->buttons = 0;
        if (actor->combatFlags & AlertStance)
            actor->buttons = ButtonB;
    }
}

#define START_SLIDE(speed)                        \
    actor->stateFlags = 0x100;                   \
    actor->flags |= 32;                          \
    actor->combatFlags |= InhibitPatrolAction;   \
    setActorAnchors(actor, 0);                   \
    playActorAnimation(actor, 116, 5);           \
    actor->attack.holdTime = 0;                  \
    actor->slideSpeed = speed;                   \
    ++actor->phase

#define ADVANCE_SLIDE()                                                \
    if (actor->lighting.frame >= 26 && actor->lighting.frame <= 37) {   \
        actor->slideSpeed *= 0.9f;                                     \
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed); \
    }

#define RESTORE_WEAPON()                                 \
    finishActorAction(actor, 69);                        \
    setAttachmentVisibility(&actor->lighting, 1, 0);    \
    actor->flags &= ~32;                                \
    actor->combatFlags &= ~InhibitPatrolAction

#define FINISH_SLIDE()                         \
    if (actor->flags & AnimationEnded) {       \
        if (actor->flags & AnchorsSet)         \
            releaseActorAnchors(actor);        \
        RESTORE_WEAPON();                      \
    }

void bs13Special(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_SLIDE(9);
        break;
    case 1:
        playBs13Events(actor);
        ADVANCE_SLIDE();
        FINISH_SLIDE();
    }
}

void bs19Slide(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_SLIDE(4);
        break;
    case 1:
        if (actor->lighting.frame <= 14) {
            actor->slideSpeed *= 0.8f;
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        } else {
            actor->slideSpeed = 9;
            ++actor->phase;
        }
    case 2:
        ADVANCE_SLIDE();
        playBs13Events(actor);
        FINISH_SLIDE();
    }
}

#define DECELERATE_STRIKE()                            \
    actor->slideSpeed -= 0.2f;                        \
    if (actor->slideSpeed < 0)                        \
        actor->slideSpeed = 0;                        \
    addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed)

#include "bs13_strike.inl"
#define BS19_STRIKE
#include "bs13_strike.inl"
#undef BS19_STRIKE

void bs19Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->slideSpeed = 25;
        aimPlayerAttack(actor);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 119, 6);
        ++actor->phase;
    case 1:
        if (actor->lighting.frame <= 38)
            turnTowardTarget(actor);
        playFrameEvents(actor, actor->type->eventLists[14]);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}

void bs19Combo(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
        actor->attack.readInput = pollChainButtons;
        actor->attack.nextWindow = &bs19ComboWindow;
        actor->attack.window = &bs19ComboWindow;
        actor->attack.nextPhase = 1;
        actor->attack.blend = 12;
        actor->slideSpeed = 8;
        actor->events = actor->type->eventLists[8];
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        i = 0;
        do {
            actor->attack.counters[i] = 0;
            ++i;
        } while (i < 3);
        break;
    case 1:
        if (actor->lighting.frame >= 41 && actor->lighting.frame <= 51) {
            DECELERATE_STRIKE();
        }
    case 2:
        playBs13Events(actor);
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}
