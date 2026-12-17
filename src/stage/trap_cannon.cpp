#include "stage_traps.h"
#include "continue.h"
#include "item_actions.h"
#include "linkage.h"
#include "weapon_effects.h"

DATA_SECTION Vec4 sideCannon[2] = {{1120, -3140, -4456, 1}, {1600, -3140, -4456, 1}};
DATA_SECTION Vec4 itemCannons[4] = {
    {2284, -1900, -4884, 1}, {2284, -1900, -5218, 1},
    {1715, -1900, -4884, 1}, {1715, -1900, -5218, 1}
};
DATA_SECTION Vec4 itemCannonTarget = {2000, -1750, -5051, 1};
DATA_SECTION Vec4 upperCannons[4] = {
    {1860, -3945, -5020, 1}, {1948, -3930, -3777, 1},
    {1940, -3945, -5020, 1}, {1804, -3750, -4463, 1}
};

TrapCannon *createTrapCannon(Vec4 *origin, Vec4 *target, int code, signed char single, signed char trigger)
{
    TrapCannon *cannon;
    TaskCallback callback;
    switch (code) {
    default:
        callback = fireItemCannon;
        break;
    case ItemCodeBase + 18:
        callback = fireTrapCannon;
    }
    cannon = (TrapCannon *)createTask(callback, 9150, sizeof(TrapCannon), "Canon");
    if (cannon) {
        cannon->alternate = emptyTask;
        copyVector(&cannon->position, origin);
        copyVector(&cannon->target, target);
        cannon->category = 13009;
        cannon->code = (unsigned short)code;
        cannon->phase = 0;
        cannon->single = single;
        cannon->delay = 0;
        cannon->trigger = trigger;
        zeroVector(&cannon->rotation);
        cannon->rotation.y = headingXZ(target->x - origin->x, target->z - origin->z);
        cannon->rotation.y += randomUnit() * 0.05235988f;
        cannon->rotation.y = wrapAngle(cannon->rotation.y);
    }
    return cannon;
}

void fireTrapCannon(void *data)
{
    TrapCannon *current = (TrapCannon *)data;
    WeaponEffect *arrow;
    if (stageSignals & EndStage)
        current->phase = 100;
    switch (current->phase) {
    case 0:
        switch (current->trigger) {
        default:
            if (--current->delay < 0)
                ++current->phase;
            break;
        case 1:
            if (stageEffectFlags & 0x8000)
                ++current->phase;
            break;
        case 2:
            if (stageEffectFlags & 0x10000)
                ++current->phase;
            break;
        case 3:
            if (playerActors[0]->stagePosition.x > 1000 && 1650 > playerActors[0]->stagePosition.x &&
                playerActors[0]->stagePosition.z > -4600 && -4250 > playerActors[0]->stagePosition.z &&
                playerActors[0]->stagePosition.y > -3300 && -2600 > playerActors[0]->stagePosition.y) {
                if (--current->delay < 0)
                    ++current->phase;
            }
        }
        break;
    case 1:
        arrow = allocateWeaponEffect(25, 0, 0, (Actor *)current);
        arrow->flags |= 2;
        copyVector(&arrow->target, &current->target);
        current->delay = 120;
        current->phase = current->single == 1 ? 100 : 0;
        break;
    case 2:
        if (--current->delay < 0)
            ++current->phase;
        break;
    case 100:
        destroyTask((Task *)data);
    }
}

void fireItemCannon(void *data)
{
    TrapCannon *cannon = (TrapCannon *)data;
    if (stageSignals & EndStage)
        cannon->phase = 100;
    switch (cannon->phase) {
    case 0:
        if (--cannon->delay > 0)
            break;
        ++cannon->phase;
    case 1:
        cannon->item = spawnItemByCode((Actor *)cannon, cannon->code, 10);
        if (!cannon->item)
            cannon->phase = 100;
        cannon->delay = 120;
        cannon->phase = cannon->single == 1 ? 99 : 0;
        break;
    case 99:
        if (!(cannon->item->flags & (ItemTriggered | FallenItem | RetireItem)))
            break;
    case 100:
        destroyTask((Task *)data);
    }
}
