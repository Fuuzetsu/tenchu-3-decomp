#include "stage_hazards.h"
#include "screen.h"

HotSpring *startHotSpring()
{
    HotSpring *spring = (HotSpring *)createTask(updateHotSpring, 9150, sizeof(HotSpring), "SPRING");
    if (spring) {
        spring->healRate = 1.0f / (gameFlags & Timing50Hz ? 25.0f : 30.0f);
        spring->damageRate = 1.0f / (gameFlags & Timing50Hz ? 10.0f : 12.0f);
        spring->cooldown = 0;
        spring->elapsed = 0;
        spring->unknown2e = 0;
    }
    return spring;
}

void updateHotSpring(void *data)
{
    HotSpring *hotSpring = (HotSpring *)data;
    Actor *player = playerActors[0];
    int active;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (!player)
        return;
    if (1 > player->health)
        return;
    active = 0;
    if ((player->stateFlags & 2) &&
        player->stagePosition.x > 7050 && 8250 > player->stagePosition.x &&
        player->stagePosition.z > -23850 && -22500 > player->stagePosition.z &&
        player->stagePosition.y > -830)
        active = 1;

    if (hotSpring->cooldown > 0) {
        if (active) {
            hotSpring->elapsed = 20000;
        } else {
            --hotSpring->cooldown;
            hotSpring->elapsed = 0;
        }
    }
    if (active) {
        int duration = (gameFlags & Timing50Hz ? 50 : 60) * 60;
        player->previousHealth = player->health;
        ++hotSpring->elapsed;
        if (hotSpring->elapsed < duration) {
            player->health += hotSpring->healRate;
            if (player->health > player->maxHealth)
                player->health = player->maxHealth;
            // The original passes the task address here, even though the callee expects an actor.
            clearActorEffect((Actor *)hotSpring);
        } else {
            hotSpring->cooldown = (short)((gameFlags & Timing50Hz ? 50 : 60) * 5);
            player->health -= hotSpring->damageRate;
            if (1 > player->health)
                player->health = 1;
        }
        healthAfterChange[player->playerIndex] = player->health;
        healthBeforeChange[player->playerIndex] = player->previousHealth;
    } else {
        hotSpring->elapsed = 0;
    }
}
