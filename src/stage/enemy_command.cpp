#include "enemy.h"

int turnInput(Actor *actor, float heading)
{
    int direction = 0;
    heading -= actor->lighting.rotation.y;
    if (heading > 3.1415927f)
        heading -= 6.2831855f;
    else if (heading < -3.1415927f)
        heading += 6.2831855f;
    if (heading < 0.0f)
        direction = 4;
    else if (heading > 0.0f)
        direction = 8;
    return direction;
}

#define QUARTER_POSITIVE()                                                            \
    actor->routeHeading = wrapAngle(actor->lighting.rotation.y + 1.5707964f);         \
    actor->scriptFlags |= TurnPositive;                                               \
    actor->commandTime = command->frames

#define QUARTER_NEGATIVE()                                                            \
    actor->routeHeading = wrapAngle(actor->lighting.rotation.y - 1.5707964f);         \
    actor->scriptFlags &= ~TurnPositive;                                              \
    actor->commandTime = command->frames

void startEnemyCommand(Actor *actor)
{
    EnemyCommand *command;
    int roll;
    float heading;
    if (actor->enemyFlags & RestartAtNearest) {
        actor->commandIndex = (unsigned short)nearestScriptPoint(actor);
        actor->enemyFlags &= ~RestartAtNearest;
    }
    command = &actor->enemyScripts[actor->scriptIndex][actor->commandIndex];
    actor->commandId = command->action & 0xffff;
    roll = randomBelow(100);
    switch (command->action) {
    case 0:
        break;
    case 1: case 2: case 6: case 7:
        actor->commandTime = command->frames;
        break;
    case 14:
        actor->commandTime = (short)randomBelow(120);
        actor->commandCounter = 0;
        actor->phase = 0;
        break;
    case 3:
        QUARTER_POSITIVE();
        break;
    case 4:
        QUARTER_NEGATIVE();
        break;
    case 5:
        actor->routeStep = 0;
    case 11:
        actor->routeTarget.x = command->x * 10.0f;
        actor->routeTarget.z = command->z * 10.0f;
        actor->commandTime = command->frames;
        break;
    case 8:
        heading = wrapAngle(command->angle * 0.017453292f);
        actor->routeHeading = heading;
        if (!command->option) {
            if (turnInput(actor, heading) & 8)
                actor->scriptFlags |= TurnPositive;
            else
                actor->scriptFlags &= ~TurnPositive;
        } else {
            if (command->option & 1)
                actor->scriptFlags &= ~TurnPositive;
            else
                actor->scriptFlags |= TurnPositive;
        }
        actor->commandTime = command->frames;
        break;
    case 9:
        if (roll < 40) {
            QUARTER_POSITIVE();
            actor->commandId = 3;
        } else if (roll < 80) {
            QUARTER_NEGATIVE();
            actor->commandId = 4;
        } else if (roll < 95) {
            actor->commandTime = command->frames;
            actor->commandId = 6;
        } else {
            actor->commandTime = command->frames;
            actor->commandId = 7;
        }
        break;
    case 10:
        if (roll < 50) {
            QUARTER_POSITIVE();
            actor->commandId = 3;
        } else {
            QUARTER_NEGATIVE();
            actor->commandId = 4;
        }
        break;
    case 12:
        actor->commandTime = 0;
        break;
    case 13:
        actor->commandTime = 0;
        break;
    case 15:
        actor->commandTime = 0;
        break;
    case 16:
        stageActors.scriptSignal = 1 << command->angle;
        ++actor->commandIndex;
        startEnemyCommand(actor);
        actor->commandTime = 0;
        break;
    case 17:
        actor->commandTime = command->frames;
        break;
    case 18: // Switch to another script in the same placement.
        actor->scriptIndex = command->angle;
        actor->commandIndex = command->option;
        actor->enemyFlags &= ~0x200;
        startEnemyCommand(actor);
        break;
    case 19:
        actor->commandTime = 0;
        break;
    case 20:
        actor->commandTime = 0;
        break;
    case 21:
        actor->commandTime = 0;
        break;
    case 22:
        actor->commandTime = 0;
        break;
    case 23:
        actor->commandTime = command->frames;
        actor->commandCounter = 0;
        break;
    case 38: // Repeat from the specified command.
        actor->commandIndex = command->angle;
        startEnemyCommand(actor);
        break;
    case 39: // The duration field holds the height threshold here.
        if (!command->angle) {
            if (actor->position.y > command->frames * 10.0f)
                actor->commandIndex = command->option;
            else
                ++actor->commandIndex;
        } else {
            if (actor->position.y < command->frames * 10.0f)
                actor->commandIndex = command->option;
            else
                ++actor->commandIndex;
        }
        startEnemyCommand(actor);
        break;
    default:
        return;
    }
    actor->scriptFlags |= CommandStarted;
}
