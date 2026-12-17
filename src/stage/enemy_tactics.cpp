#include "enemy_behavior.h"
#include "screen.h"

int rollTactic(TacticWeights *table)
{
    int i;
    int randomValue = randomBelow(100);
    int cumulative = 0;
    for (i = 0; i < table->count; ++i) {
        if (table->weights[i]) {
            cumulative += table->weights[i];
            if (randomValue < cumulative)
                return i;
        }
    }
    return -1;
}

int selectRangeTactic(Actor *actor, RangeTactics *tactics, float nearRange, float farRange)
{
    if (actor->combatFlags & PlayerContact)
        return rollTactic(&tactics->contact);
    if (actor->targetDistance < nearRange)
        return rollTactic(&tactics->near);
    if (actor->targetDistance < farRange)
        return rollTactic(&tactics->far);
    return -1;
}

void startEnemyTactic(Actor *actor, int tactic, int frames)
{
    switch (tactic) {
    case 0:
        actor->behaviorInput = 0;
        actor->behaviorPhase = 20;
        break;
    case 1:
        actor->behaviorInput = Up;
        actor->behaviorPhase = 30;
        break;
    case 2:
        actor->behaviorInput = Down;
        actor->behaviorPhase = 30;
        break;
    case 3:
        actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;
        actor->behaviorPhase = 30;
        break;
    case 4:
        actor->behaviorInput = 0;
        actor->queuedInput = 0x10000;
        break;
    case 5:
        actor->behaviorInput = 0;
        actor->queuedInput = 0x20000;
        break;
    case 6:
        actor->behaviorInput = 0;
        actor->queuedInput = randomInt() & 1 ? 0x80000 : 0x40000;
        break;
    case 7:
        actor->behaviorPhase = 13;
        break;
    case 8:
        actor->behaviorInput = 0;
        actor->queuedInput = 0x100;
        break;
    case 9:
        actor->behaviorInput = 0;
        actor->queuedInput = 0x100000;
        break;
    case 10:
        actor->behaviorInput = 0x40000000;
        break;
    case 11:
        actor->behaviorInput = 0;
        actor->behaviorPhase = 40;
        break;
    case 12:
        actor->behaviorInput = 0;
        actor->behaviorPhase = 10;
    }
    actor->behaviorTimer = gameFlags & Timing50Hz ? frames * 50 / 60 : frames;
}
