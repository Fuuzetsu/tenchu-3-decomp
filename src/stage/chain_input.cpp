#include "combo.h"
#include "enemy.h"

// Once a separate action wins, neither the current nor the next
// input reader can replace it while the window is opening.
#define QUEUE_FOLLOWUP(action)                   \
    actor->attack.followup = action;             \
    actor->attack.nextInput = idleActor;         \
    actor->attack.readInput = idleActor

int tryChainAction(Actor *actor)
{
    if (actor->queuedInput & 3) {
        QUEUE_FOLLOWUP(ChainAction58);
        return 1;
    }
    return tryChainMovement(actor);
}

int tryChainButtons(Actor *actor)
{
    int accepted = 0;
    accepted = tryChainAction(actor);
    if (!accepted && (actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
        QUEUE_FOLLOWUP(ChainAction57);
        accepted = 1;
    }
    return accepted;
}

int tryChainMovement(Actor *actor)
{
    int accepted = 0;
    if (actor->stickSpeed > 0 && (actor->buttons & ButtonA)) {
        QUEUE_FOLLOWUP(ChainAction19);
        accepted = 1;
    }
    return accepted;
}

void readQueuedChain(Actor *actor)
{
    if (actor->queuedInput & 3) {
        QUEUE_FOLLOWUP(ChainAction58);
    }
}

void readChainButtons(Actor *actor)
{
    if (actor->queuedInput & 3) {
        QUEUE_FOLLOWUP(ChainAction58);
    } else if ((actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
        QUEUE_FOLLOWUP(ChainAction57);
    }
}

void pollChainButtons(Actor *actor)
{
    tryChainButtons(actor);
}

void pollChainAction(Actor *actor)
{
    tryChainAction(actor);
}

int tryQueuedChain(Actor *actor)
{
    if (actor->queuedInput & 2) {
        QUEUE_FOLLOWUP(ChainAction58);
        return 1;
    }
    if (actor->queuedInput & 4) {
        QUEUE_FOLLOWUP(ChainAction57);
        return 1;
    }
    if (actor->queuedInput & 0xf0000) {
        QUEUE_FOLLOWUP(ChainAction19);
        return 1;
    }
    return 0;
}
