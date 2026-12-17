#include "enemy.h"
#include "model.h"
#include "model_motion.h"
#include "screen.h"
#include "stage_items.h"
#include "stage_resources.h"

WorldItem *spawnStagePickup(const Vec4 *position, int category)
{
    WorldItem *current;
    unsigned flags;
    switch (category) {
    case ItemCodeBase + ItemId::DoorKey: case ItemCodeBase + ItemId::PowderBox:
    case ItemCodeBase + 51: case ItemCodeBase + 52:
        flags = KeepItem;
        break;
    default:
        flags = 0;
    }
    current = (WorldItem *)allocateWorldItem(setupStagePickup, setupStagePickup, flags);
    if (current) {
        initWorldItem(current, position, category, flags);
        current->owner = 0;
        current->ownerAction = 0;
        current->phase = 0;
    }
    return current;
}

WorldItem *spawnBundle(const Vec4 *position, unsigned short code, short count)
{
    WorldItem *current;
    unsigned flags = 0;
    current = (WorldItem *)allocateWorldItem(setupStagePickup, setupStagePickup, flags);
    if (current) {
        initWorldItem(current, position, ItemCodeBase + 53, flags);
        current->owner = 0;
        current->ownerAction = 0;
        current->phase = 0;
        if (code == ItemCodeBase + 53) {
            if (gameFlags & SplitScreen)
                current->contents = bundleChoices[currentStage][randomBelow(5)];
            else if (currentStage < 28) {
                switch (stageLayout) {
                default:
                    current->contents = bundleChoices[currentStage][randomBelow(5)];
                    break;
                case 1:
                    current->contents = secondChoices[currentStage][randomBelow(5)];
                    break;
                case 2:
                    current->contents = thirdChoices[currentStage][randomBelow(5)];
                }
            } else {
                switch (stageLayout) {
                default:
                    current->contents = lateBundleChoices[currentStage - 28][randomBelow(5)];
                    break;
                case 1:
                    current->contents = lateSecondChoices[currentStage - 28][randomBelow(5)];
                    break;
                case 2:
                    current->contents = lateThirdChoices[currentStage - 28][randomBelow(5)];
                }
            }
            current->quantity = count + randomBelow(2);
        } else {
            current->contents = code;
            current->quantity = count;
        }
    }
    return current;
}

void setupStagePickup(void *data)
{
    WorldItem *item = (WorldItem *)data;
    switch (item->phase) {
    case 0:
        switch (item->category) {
        case ItemCodeBase:
        case ItemCodeBase + 2: case ItemCodeBase + 3: case ItemCodeBase + 4:
        case ItemCodeBase + 5: case ItemCodeBase + 6: case ItemCodeBase + 7:
        case ItemCodeBase + 9: case ItemCodeBase + 11: case ItemCodeBase + 12:
        case ItemCodeBase + 13: case ItemCodeBase + 14: case ItemCodeBase + 17:
        case ItemCodeBase + 18: case ItemCodeBase + 19: case ItemCodeBase + 20:
        case ItemCodeBase + 21: case ItemCodeBase + 22: case ItemCodeBase + 23:
        case ItemCodeBase + 24: case ItemCodeBase + 25: case ItemCodeBase + 26:
        case ItemCodeBase + 27: case ItemCodeBase + 29: case ItemCodeBase + 30:
        case ItemCodeBase + 43: case ItemCodeBase + 44: case ItemCodeBase + 45:
        case ItemCodeBase + 46: case ItemCodeBase + 48: case ItemCodeBase + ItemId::PowderBox:
        case ItemCodeBase + 51: case ItemCodeBase + 53: case ItemCodeBase + 56:
        case ItemCodeBase + 57: case ItemCodeBase + 58: case ItemCodeBase + 59:
            item->action = updatePlacedItem;
            registerWorldItem(item);
            activateWorldItem(item);
            break;
        case ItemCodeBase + 10:
            item->action = armMine;
            break;
        case ItemCodeBase + 41:
            item->action = placeTrap;
            break;
        case ItemCodeBase + ItemId::DoorKey: case ItemCodeBase + 52:
            item->action = landKey;
            break;
        default:
            releaseWorldItem((Task *)data);
            return;
        }
        ++item->phase;
        break;
    case 1:
        initSharedModel(&item->lighting, 0, 0, &legacyItems[item->category - ItemCodeBase], 0);
        ++item->phase;
        item->lighting.unknown166 = 30;
    case 2:
        initBaseMotion(&item->lighting, 0);
        copyVector(&item->lighting.position, &item->position);
        copyVector(&item->shadow.center, &item->lighting.position);
        switch (item->category) {
        case ItemCodeBase + 23:
        case ItemCodeBase + 27:
            item->lighting.rotation.x = 1.5707964f;
        default:
            break;
        case ItemCodeBase + 30:
            createPinwheelBlade(item);
            item->lighting.rotation.x = 1.5707964f;
            break;
        case ItemCodeBase + 56:
        case ItemCodeBase + 57:
            item->variant = rollFunds(item->category);
            if (!item->variant)
                retireWorldItem(item);
        }
        item->postAction = emptyTask;
        item->update = updateWorldItem;
        item->alternate = item->category == ItemCodeBase + ItemId::DoorKey ? drawWorldKey : drawWorldItem;
        item->phase = 0;
    }
}
