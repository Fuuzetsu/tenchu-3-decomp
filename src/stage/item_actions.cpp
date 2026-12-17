#include "character.h"
#include "results.h"
#include "stage.h"

signed char currentArea;
StageBox stage2ItemBox = {950, 1120, 0, -100, -3400, -3500};
extern StageBox stage3ItemBoxes[2];

// An unlocked door consumes the key after its icon shrinks. The powder
// box instead goes straight to the player's item action.
int stage2ItemAction(int item)
{
    switch (item) {
    case ItemId::DoorKey:
        if (currentArea == 55 && !testPlayerBox(&stage2ItemBox, 0) &&
            unlockAreaDoor())
            return DeferItemUse;
        return RefuseItemUse;
    }
    return UseNormalItemRules;
}

int stage3ItemAction(int item)
{
    switch (item) {
    case ItemId::DoorKey:
        if (currentArea == 78) {
            if (missionStats[0].character == Tesshu &&
                !testPlayerBox(&stage3ItemBoxes[0], 0) && unlockAreaDoor())
                return DeferItemUse;
        } else if (currentArea == 93) {
            if (missionStats[0].character != Tesshu &&
                !testPlayerBox(&stage3ItemBoxes[1], 0) && unlockAreaDoor())
                return DeferItemUse;
        }
        return RefuseItemUse;
    }
    return UseNormalItemRules;
}

int stage4ItemAction(int item)
{
    switch (missionStats[0].character) {
    case Rikimaru:
        return UseNormalItemRules;
    case Ayame:
        if (item == ItemId::PowderBox) {
            if (stageArea(&mission->player->position, 0) == 49)
                return AllowItemUse;
            return RefuseItemUse;
        }
        break;
    case Tesshu:
        if (item == ItemId::DoorKey)
            return RefuseItemUse;
    }
    return UseNormalItemRules;
}

int defaultItemAction(int item)
{
    return UseNormalItemRules;
}
