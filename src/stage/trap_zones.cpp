#include "stage_traps.h"
#include "body_list.h"
#include "continue.h"

int selectTrapZone()
{
    Actor *player = playerActors[0];
    if (player) {
        if (stageEffectFlags & 0x1000)
            return 3;
        if (player->stagePosition.x > 1500 && 3600 > player->stagePosition.x &&
            player->stagePosition.z > -5600 && -2000 > player->stagePosition.z &&
            player->stagePosition.y > -1100 && -600 > player->stagePosition.y)
            return 1;
        if (player->stagePosition.x > 1700 && 2060 > player->stagePosition.x &&
            player->stagePosition.z > -5000 && -3500 > player->stagePosition.z &&
            player->stagePosition.y > -4100 && -3720 > player->stagePosition.y)
            return 4;
        if (player->stagePosition.x > 1720 && 3115 > player->stagePosition.x &&
            player->stagePosition.z > -1815 && -500 > player->stagePosition.z &&
            player->stagePosition.y > -1100 && -600 > player->stagePosition.y)
            return 2;
        if (player->stagePosition.x > 1000 && 1560 > player->stagePosition.x &&
            player->stagePosition.z > -2400 && -850 > player->stagePosition.z &&
            player->stagePosition.y > -1100 && 20 > player->stagePosition.y)
            return 7;
        if (player->stagePosition.x > 1000 && 1590 > player->stagePosition.x &&
            player->stagePosition.z > -5070 && -4000 > player->stagePosition.z &&
            player->stagePosition.y > -4600 && 2600 > player->stagePosition.y)
            return 9;
    }
    return 0;
}

void registerTrap(TrapBody *trap)
{
    if (!(trap->flags & TrapRegistered)) {
        registerActor(trap);
        trap->flags |= TrapRegistered;
    }
    assignActorSerial(trap);
}

void unregisterTrap(TrapBody *trap)
{
    if (trap->flags & TrapRegistered) {
        unregisterActor(trap);
        trap->flags &= ~TrapRegistered;
    }
}
