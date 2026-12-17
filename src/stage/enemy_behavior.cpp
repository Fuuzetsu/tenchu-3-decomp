#include "enemy_behavior.h"

void updateEnemyInput(Actor *actor)
{
    actor->buttons = chooseEnemyInput(actor);
}

void advanceEnemy(Actor *actor)
{
    actor->buttons = Up;
}

void holdEnemy(Actor *actor)
{
    actor->buttons = 0;
}

void chooseEnemyClashInput(Actor *actor)
{
    switch (actor->phase) {
    case 1:
        actor->behaviorPhase = 0;
        actor->clashAttempt = 0;
        break;
    case 2:
        switch (actor->behaviorPhase) {
        case 0:
            actor->clash.presses = actor->type->clashMinPresses + randomBelow(actor->type->clashPressRange);
            ++actor->behaviorPhase;
        }
        break;
    case 3:
        switch (actor->clashAttempt) {
        case 0:
            if (actor->lighting.frame >= actor->type->clashFollowFrame + 3) {
                if (randomBelow(3))
                    actor->buttons = ButtonX;
                ++actor->clashAttempt;
            }
        }
    }
}

int canRequestAction94(Actor *actor)
{
    ActorAnimation *animation;
    if (!actor->flags9c)
        return 0;
    animation = &actor->animations[224];
    if (animation->offset != 25 && actor->enemyTarget == playerActors[0])
        return 1;
    return 0;
}

// The placement encodes the trigger as three bits in a different order
// from the alert history. A match switches to the second route once.
int selectAlertScript(Actor *actor)
{
    int change = 0;
    if ((actor->enemyFlags >> 6) & 7) {
        switch ((actor->enemyFlags >> 6) & 7) {
        case 1:
            if (actor->alertHistory & WatchedTarget)
                change = 1;
            break;
        case 2:
            if (actor->alertHistory & SearchedArea)
                change = 1;
            break;
        case 4:
            if (actor->alertHistory & EnteredCombat)
                change = 1;
            break;
        case 3:
            if (actor->alertHistory & (WatchedTarget | SearchedArea))
                change = 1;
            break;
        case 5:
            if (actor->alertHistory & (WatchedTarget | EnteredCombat))
                change = 1;
            break;
        case 6:
            if (actor->alertHistory & (SearchedArea | EnteredCombat))
                change = 1;
            break;
        case 7:
            if (actor->alertHistory & (SearchedArea | WatchedTarget | EnteredCombat))
                change = 1;
        }
        if (change) {
            actor->scriptIndex = 1;
            actor->commandIndex = 0;
            actor->alertHistory = 0;
            actor->enemyFlags |= 0x200;
        }
    }
    return 0;
}
