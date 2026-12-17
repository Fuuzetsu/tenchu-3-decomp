#include "bs03_actions.h"
#include "enemy.h"

void readBs03Guard(Actor *actor)
{
    actor->buttons = 0;
    if (!enemyMode && randomBelow(100) < 75)
        actor->buttons = ButtonB;
}

// The ordinary enemy chain also uses this mapping.
void playFourAttackEvents(Actor *actor)
{
    switch (actor->animation) {
    case 116: playFrameEvents(actor, actor->type->eventLists[8]); break;
    case 117: playFrameEvents(actor, actor->type->eventLists[9]); break;
    case 118: playFrameEvents(actor, actor->type->eventLists[10]); break;
    case 119: playFrameEvents(actor, actor->type->eventLists[11]);
    }
}

#define START_STRIKE()                               \
    actor->stateFlags |= 0x100;                      \
    actor->flags |= 32;                              \
    actor->combatFlags |= InhibitPatrolAction

#define END_STRIKE()                                 \
    actor->stateFlags &= ~0x100;                     \
    actor->flags &= ~32;                             \
    actor->combatFlags &= ~InhibitPatrolAction

void bs03Attack59(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 118, 8);
        ++actor->phase;
    case 1:
        playFourAttackEvents(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        END_STRIKE();
        releaseActorAnchors(actor);
        finishActorAction(actor, 70);
    }
}

#define SIMPLE_STRIKE(name, clip, recovery)               \
    void name(Actor *actor)                               \
    {                                                     \
        switch (actor->phase) {                           \
        case 0:                                           \
            START_STRIKE();                               \
            playActorAnimation(actor, clip, 8);           \
            ++actor->phase;                               \
        case 1:                                           \
            playFourAttackEvents(actor);                  \
            if (!(actor->flags & AnimationEnded))         \
                break;                                    \
            END_STRIKE();                                 \
            finishActorAction(actor, recovery);           \
        }                                                 \
    }

SIMPLE_STRIKE(bs03Special, 116, 69)
SIMPLE_STRIKE(bs03Attack57, 119, 70)

void bs03Strike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 117, 10);
        actor->attack.holdTime = 0;
        ++actor->phase;
        break;
    case 1:
        endAttack(actor);
        ++actor->phase;
    case 2:
        playFourAttackEvents(actor);
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            finishActorAction(actor, 69);
            END_STRIKE();
        }
    }
}

void bs03Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 85, 6);
        ++actor->phase;
    case 1:
        ++actor->phase;
    case 2:
        playFrameEvents(actor, bs03Attack58Events);
        if (!(actor->flags & AnimationEnded))
            break;
        END_STRIKE();
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}
