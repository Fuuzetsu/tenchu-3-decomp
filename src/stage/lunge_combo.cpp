#include "attack_selection.h"
#include "enemy.h"
#include "enemy_combo.h"
#include "linkage.h"

DATA_SECTION AttackWindow em10Lunge = {19, 25, 2};
DATA_SECTION AttackWindow em23Lunge = {19, 25, 2};
DATA_SECTION AttackWindow em23Finish = {40, 60, 2};

#define LUNGE_READERS(name, second, lunge)                   \
    void name##LungeEnd(Actor *actor)                       \
    {                                                       \
        if (actor->pressedButtons & ButtonX) {               \
            actor->attack.animation = 122;                  \
            actor->attack.nextInput = idleActor;            \
            actor->attack.nextPhase = 4;                    \
            actor->attack.followup = ChainContinue;         \
            actor->attack.blend = 2;                        \
            actor->attack.hitPlayer = 0;                    \
            actor->attack.nextWindow = &lunge;              \
            actor->slideSpeed = 12;                        \
        }                                                   \
    }                                                       \
    void name##ThirdStrike(Actor *actor)                     \
    {                                                       \
        if (actor->pressedButtons & ButtonX) {               \
            actor->attack.animation = 118;                  \
            actor->attack.nextInput = idleActor;            \
            actor->attack.nextPhase = 3;                    \
            actor->attack.followup = ChainContinue;         \
            actor->attack.blend = 2;                        \
            actor->attack.hitPlayer = 0;                    \
            actor->attack.nextWindow = &second;             \
            actor->slideSpeed = 11;                        \
        }                                                   \
    }                                                       \
    void name##SecondStrike(Actor *actor)                    \
    {                                                       \
        if (actor->pressedButtons & ButtonX) {               \
            actor->attack.animation = 117;                  \
            actor->attack.readInput = idleActor;            \
            actor->attack.nextInput = name##ThirdStrike;    \
            actor->attack.nextPhase = 2;                    \
            actor->attack.followup = ChainContinue;         \
            actor->attack.blend = 2;                        \
            actor->attack.hitPlayer = 0;                    \
            actor->attack.nextWindow = &second;             \
        }                                                   \
    }

LUNGE_READERS(em10, em10Second, em10Lunge)
LUNGE_READERS(em23Guard, em23Second, em23Lunge)

void em23LungeEnd(Actor *actor)
{
    if (!tryChainButtons(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 122;
        actor->attack.readInput = pollChainButtons;
        actor->attack.nextInput = idleActor;
        actor->attack.nextPhase = 4;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 2;
        actor->attack.hitPlayer = 0;
        actor->attack.nextWindow = &em23Lunge;
        actor->slideSpeed = 12;
    }
}

void em23ThirdStrike(Actor *actor)
{
    if (!tryChainButtons(actor) && (actor->pressedButtons & ButtonX)) {
        if (useDirectionalAttack(actor)) {
            actor->attack.animation = 121;
            actor->attack.readInput = pollChainButtons;
            actor->attack.nextInput = em23LungeEnd;
            actor->attack.nextPhase = 3;
            actor->attack.followup = ChainContinue;
            actor->attack.blend = 0;
            actor->attack.hitPlayer = 0;
            actor->attack.nextWindow = &em23Lunge;
            actor->slideSpeed = 12;
        } else {
            actor->attack.animation = 118;
            actor->attack.readInput = pollChainButtons;
            actor->attack.nextInput = readChainButtons;
            actor->attack.nextPhase = 3;
            actor->attack.followup = ChainContinue;
            actor->attack.blend = 2;
            actor->attack.hitPlayer = 0;
            actor->attack.nextWindow = &em23Finish;
            actor->slideSpeed = 11;
        }
    }
}

void em23SecondStrike(Actor *actor)
{
    if (!tryChainButtons(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 117;
        actor->attack.readInput = pollChainButtons;
        actor->attack.nextInput = em23ThirdStrike;
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 2;
        actor->attack.hitPlayer = 0;
        actor->attack.nextWindow = &em23Second;
    }
}

#define EM10
void em10Combo(Actor *actor)
#include "lunge_combo.inl"
#undef EM10

void em23GuardCombo(Actor *actor)
#include "lunge_combo.inl"

// The playable version can start the lunge in mid-combo.
void em23Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        if ((actor->buttons & RightTrigger) && useDirectionalAttack(actor)) {
            actor->attack.animation = 121;
            actor->attack.readInput = em23LungeEnd;
            actor->attack.window = &em23Lunge;
            actor->attack.blend = 0;
            actor->events = actor->type->eventLists[11];
        } else {
            actor->attack.animation = 116;
            actor->attack.readInput = em23SecondStrike;
            actor->attack.window = &em23First;
            actor->attack.blend = 0;
            actor->events = actor->type->eventLists[8];
        }
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.nextWindow = actor->attack.window;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        actor->slideSpeed = 12;
        break;
    case 1: case 2: case 3: case 4: case 5:
        switch (actor->animation) {
        case 118:
            if (!(actor->flags & AnimationEnded))
                break;
            releaseActorAnchors(actor);
            playActorAnimation(actor, 120, 2);
            actor->events = actor->type->eventLists[10];
            setJointAnchors(actor);
            endAttack(actor);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            break;
        case 119:
            if (!(actor->flags & AnimationEnded))
                break;
            endAttack(actor);
            releaseActorAnchors(actor);
            playActorAnimation(actor, 120, 2);
            setJointAnchors(actor);
            actor->events = actor->type->eventLists[10];
            break;
        case 117:
            actor->events = actor->type->eventLists[9];
            break;
        case 120:
            if (actor->lighting.frame < 18) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
            break;
        case 121:
            if (actor->lighting.frame < 12) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
            actor->events = actor->type->eventLists[11];
            break;
        case 122:
            if (actor->lighting.frame < 12) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.94f;
            }
            actor->events = actor->type->eventLists[12];
        }
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}
