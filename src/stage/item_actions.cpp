#include "results.h"
#include "stage.h"

signed char currentArea;
StageBox stage2ItemBox = {950, 1120, 0, -100, -3400, -3500};
extern StageBox stage3ItemBoxes[2];

// Return -1 to use the regular item rules. Zero rejects the use,
// one defers it to the stage and two consumes the selected item.
int stage2ItemAction(int item)
{
    switch (item) {
    case 49:
        if (currentArea == 55 && !testPlayerBox(&stage2ItemBox, 0) &&
            consumeAreaTrigger())
            return 1;
        return 0;
    }
    return -1;
}

int stage3ItemAction(int item)
{
    switch (item) {
    case 49:
        if (currentArea == 78) {
            if (missionStats[0].character == 2 &&
                !testPlayerBox(&stage3ItemBoxes[0], 0) && consumeAreaTrigger())
                return 1;
        } else if (currentArea == 93) {
            if (missionStats[0].character != 2 &&
                !testPlayerBox(&stage3ItemBoxes[1], 0) && consumeAreaTrigger())
                return 1;
        }
        return 0;
    }
    return -1;
}

int stage4ItemAction(int item)
{
    switch (missionStats[0].character) {
    case 0:
        return -1;
    case 1:
        if (item == 50) {
            if (stageArea(&mission->player->position, 0) == 49)
                return 2;
            return 0;
        }
        break;
    case 2:
        if (item == 49)
            return 0;
    }
    return -1;
}

int defaultItemAction(int item)
{
    return -1;
}
