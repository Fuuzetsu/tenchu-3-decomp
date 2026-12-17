#include "bs16_actions.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION AttackWindow bs16First = {35, 40, 2};
DATA_SECTION AttackWindow bs16Later = {25, 30, 2};
DATA_SECTION AttackWindow bs17First = {41, 49, 2};
DATA_SECTION AttackWindow bs17Later = {17, 21, 0};

#define NEXT_HIT(clip, next, window, number)      \
    actor->attack.animation = clip;              \
    actor->attack.nextInput = next;              \
    actor->attack.nextWindow = &window;          \
    actor->attack.nextPhase = number;            \
    actor->attack.followup = ChainContinue;      \
    actor->attack.blend = 10

void bs16Third(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        NEXT_HIT(118, idleActor, bs16Later, 3);
        ++actor->attack.hitPlayer;
    }
}

void bs16Second(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        NEXT_HIT(117, bs16Third, bs16Later, 2);
        actor->slideSpeed = 4;
        ++actor->attack.hitPlayer;
    }
}

void bs17Third(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        NEXT_HIT(118, idleActor, bs17Later, 3);
        actor->slideSpeed = 8;
        ++actor->attack.hitPlayer;
    }
}

void bs17Second(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        NEXT_HIT(117, bs17Third, bs17Later, 2);
        ++actor->attack.hitPlayer;
    }
}

#define START_COMBO(reader, first)                      \
    actor->attack.animation = 116;                      \
    actor->attack.readInput = reader;                   \
    actor->attack.nextWindow = &first;                  \
    actor->attack.window = &first;                      \
    actor->attack.counters[3] = 0;                      \
    actor->attack.counters[2] = 0;                      \
    actor->attack.counters[1] = 0;                      \
    actor->attack.counters[0] = 0;                      \
    actor->attack.delay = 0;                            \
    actor->attack.autoAim = 1;                          \
    actor->attack.holdTime = 0;                         \
    actor->attack.hitPlayer = 0;                        \
    actor->attack.blend = 0;                            \
    actor->events = actor->type->eventLists[8]

void bs16Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_COMBO(bs16Second, bs16First);
        break;
    case 1: case 2: case 3:
        switch (actor->animation) {
        case 116:
            actor->events = actor->type->eventLists[8];
            break;
        case 117:
            if (actor->lighting.frame >= 19 && actor->lighting.frame <= 25) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
            actor->events = actor->type->eventLists[9];
            break;
        case 118:
            actor->events = actor->type->eventLists[10];
        }
    }
    playFrameEvents(actor, actor->events);
    stepGuardChain(actor);
}

void bs17Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_COMBO(bs17Second, bs17First);
        break;
    case 1: case 2: case 3:
        switch (actor->animation) {
        case 116:
            actor->events = actor->type->eventLists[8];
            break;
        case 117:
            actor->events = actor->type->eventLists[9];
            break;
        case 118:
            actor->events = actor->type->eventLists[10];
            if (actor->lighting.frame >= 20 && actor->lighting.frame <= 26) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
        }
    }
    playFrameEvents(actor, actor->events);
    stepGuardChain(actor);
}
