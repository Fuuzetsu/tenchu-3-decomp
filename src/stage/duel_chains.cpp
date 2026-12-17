#include "duel.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION AttackWindow pl20First = {16, 32, 2};
DATA_SECTION AttackWindow pl20Second = {24, 39, 2};
DATA_SECTION AttackWindow pl20Later = {33, 36, 2};
DATA_SECTION AttackWindow pl01First = {18, 28, 2};
DATA_SECTION AttackWindow pl01Second = {13, 25, 2};
DATA_SECTION AttackWindow pl01Third = {13, 25, 2};
DATA_SECTION AttackWindow pl01Last = {18, 80, 0};
DATA_SECTION AttackWindow pl01Down = {18, 28, 2};
DATA_SECTION AttackWindow pl02First = {16, 32, 2};
DATA_SECTION AttackWindow pl02Second = {24, 39, 2};
DATA_SECTION AttackWindow pl02Last = {33, 36, 2};

DATA_SECTION ActorFrameEvent pl20Finisher[] = {
    {9, FrameEffect, 2, 2}, {13, FrameEffect, 2, 3}, {21, FrameEffect, 2, 2},
    {26, FrameDamage, 20, 20}, {26, FrameBeginAttack, 0x1a20010, 0x30000},
    {26, FrameSound, 16, 0}, {27, FrameEffect, 2, 2}, {29, FrameShake, 1, 0},
    {30, FrameVoice, 17, 0}, {30, FrameVibrate, 100, 30}, {33, FrameEndAttack, 0, 0},
    {34, FrameEffect, 2, 2}, {35, FrameEffect, 2, 3}, {38, FrameFootstep, 2, 0},
    {88, FrameEffect, 2, 2}, {-1, FrameEnd, ~0u, ~0u}
};

#define QUEUE_STRIKE(next, stage, frames)     \
    actor->attack.nextInput = next;          \
    actor->attack.nextPhase = stage;         \
    actor->attack.followup = ChainContinue;  \
    actor->attack.blend = frames;            \
    actor->attack.hitPlayer = 0

#define BRANCH_STRIKE(clip, next, stage, windowPtr) \
    actor->attack.animation = clip;                 \
    actor->attack.readInput = idleActor;           \
    QUEUE_STRIKE(next, stage, 2);                  \
    actor->attack.nextWindow = windowPtr

void pl20Fourth(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 126;
        QUEUE_STRIKE(idleActor, 4, 2);
        actor->attack.nextWindow = &pl20Later;
        actor->slideSpeed = 8;
    }
}

void pl20DownFinish(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 124;
        QUEUE_STRIKE(idleActor, 3, 2);
        actor->attack.nextWindow = &pl20Later;
        actor->slideSpeed = 8;
    }
}

void pl20Third(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        BRANCH_STRIKE(120, pl20Fourth, 3, &pl20Later);
    }
}

void pl20SecondHit(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        if (actor->buttons & Down) {
            BRANCH_STRIKE(118, pl20DownFinish, 2, &pl20Second);
        } else {
            BRANCH_STRIKE(118, pl20Third, 2, &pl20Second);
        }
    }
}

void pl01Fourth(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 122;
        QUEUE_STRIKE(idleActor, 4, 0);
        actor->attack.nextWindow = &pl01Last;
    }
}

void pl01DownFinish(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 119;
        QUEUE_STRIKE(idleActor, 3, 2);
        actor->slideSpeed = 7;
    }
}

void pl01ThirdHit(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        BRANCH_STRIKE(120, pl01Fourth, 3, &pl01Third);
    }
}

void pl01SecondHit(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        if (actor->buttons & Down) {
            BRANCH_STRIKE(118, pl01DownFinish, 2, &pl01Down);
        } else {
            BRANCH_STRIKE(118, pl01ThirdHit, 2, &pl01Second);
        }
    }
}

void pl02FinalHit(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        if (randomBelow(100) > 70) {
            actor->attack.extraAnimation = 121;
            actor->attack.delay = 0;
        } else {
            actor->attack.extraAnimation = 120;
            actor->attack.delay = 30;
        }
        actor->attack.animation = 118;
        QUEUE_STRIKE(idleActor, 3, 2);
        actor->attack.nextWindow = &pl02Last;
    }
}

void pl02SecondHit(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        BRANCH_STRIKE(117, pl02FinalHit, 2, &pl02Second);
        actor->slideSpeed = 3;
    }
}

#define BEGIN_DUEL_CHAIN(reader, first, speed)      \
    actor->attack.animation = 116;                  \
    actor->attack.readInput = reader;               \
    actor->attack.nextWindow = &first;              \
    actor->attack.window = &first;                  \
    actor->attack.counters[3] = 0;                  \
    actor->attack.counters[2] = 0;                  \
    actor->attack.counters[1] = 0;                  \
    actor->attack.counters[0] = 0;                  \
    actor->attack.delay = 0;                        \
    actor->attack.autoAim = 1;                      \
    actor->attack.holdTime = 0;                     \
    actor->attack.hitPlayer = 0;                    \
    actor->attack.blend = 0;                        \
    actor->slideSpeed = speed;                      \
    actor->events = actor->type->eventLists[8]

#define SLIDE_BETWEEN(start, end, decay)                                \
    if (actor->lighting.frame >= start && actor->lighting.frame <= end) { \
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed); \
        actor->slideSpeed *= decay;                                     \
    }

void pl20DuelCombo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_DUEL_CHAIN(pl20SecondHit, pl20First, 8.5f);
        break;
    case 2: case 3: case 4: case 5:
        switch (actor->animation) {
        case 118:
            actor->events = actor->type->eventLists[9];
            break;
        case 120:
            actor->events = actor->type->eventLists[10];
            break;
        case 124:
            actor->events = pl20Finisher;
            SLIDE_BETWEEN(16, 34, 0.94f);
            break;
        case 126:
            actor->events = actor->type->eventLists[11];
            SLIDE_BETWEEN(7, 17, 0.93f);
        }
    }
    playFrameEvents(actor, actor->events);
    stepGuardChain(actor);
}

void pl01DuelCombo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_DUEL_CHAIN(pl01SecondHit, pl01First, 8.5f);
        break;
    case 2:
        if (actor->lighting.frame <= 16) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.94f;
        }
    case 3: case 4: case 5:
        switch (actor->animation) {
        case 118:
            actor->events = actor->type->eventLists[9];
            break;
        case 120:
            actor->events = actor->type->eventLists[10];
            break;
        case 119:
            SLIDE_BETWEEN(15, 26, 0.6f);
            actor->events = actor->type->eventLists[12];
            break;
        case 122:
            actor->events = actor->type->eventLists[11];
        }
    }
    playFrameEvents(actor, actor->events);
    stepGuardChain(actor);
}

void pl02DuelCombo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_DUEL_CHAIN(pl02SecondHit, pl02First, 3);
        break;
    case 1: case 2: case 3: case 4: case 5:
        switch (actor->animation) {
        case 116:
            SLIDE_BETWEEN(4, 14, 0.9f);
            break;
        case 117:
            actor->events = actor->type->eventLists[9];
            SLIDE_BETWEEN(4, 14, 0.9f);
            break;
        case 118:
            if (!(actor->flags & AnimationEnded))
                break;
            playActorAnimation(actor, 119, 2);
            break;
        case 119:
            if (++actor->attack.delay < 30)
                return;
            endAttack(actor);
            releaseActorAnchors(actor);
            playActorAnimation(actor, actor->attack.extraAnimation, 2);
            actor->slideSpeed = actor->attack.extraAnimation != 121 ? 7.0f : 50.0f;
            break;
        case 120:
            SLIDE_BETWEEN(4, 14, 0.9f);
            actor->damage = 20;
            actor->impactTime = 20;
            actor->events = actor->type->eventLists[10];
            break;
        case 121:
            actor->damage = 50;
            actor->impactTime = 50;
            actor->events = actor->type->eventLists[12];
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed -= 5;
            if (actor->slideSpeed < 0)
                actor->slideSpeed = 0;
        }
    }
    playFrameEvents(actor, actor->events);
    stepGuardChain(actor);
}
