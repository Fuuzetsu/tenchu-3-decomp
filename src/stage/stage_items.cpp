#include "inventory.h"
#include "controller.h"
#include "enemy_data.h"
#include "stage_items.h"
#include "stage_resources.h"

WorldItem *startStageItems()
{
    WorldItem *loader;
    if (onlineSessionActive() && !isSessionHost())
        return 0;
    loader = (WorldItem *)allocateWorldItem(loadStageItems, loadStageItems, KeepItem | SkipItemModelRelease);
    if (loader) {
        loader->phase = 0;
        loader->placements.ready = 0;
    }
    return loader;
}

// The base list covers 31 stages. Each additional layout has only
// stages 0 to 9 and 29 to 30, removing 19 intervening slots.
#define SELECT_ENEMY_LAYOUT(field, table, base, gap)                               \
    switch (enemyLayout) {                                                         \
    default: manager->placements.field = table + (base) + currentStage; break;     \
    case 1: manager->placements.field = table + (base + gap) + currentStage; break;\
    case 2: manager->placements.field = table + (base + gap + 12) + currentStage;  \
    }

#define SELECT_PLACEMENTS(field, table)                                            \
    if (currentStage < 10) {                                                       \
        switch (stageLayout) {                                                     \
        default: SELECT_ENEMY_LAYOUT(field, table, 0, 31); break;                  \
        case 1: SELECT_ENEMY_LAYOUT(field, table, 55, 12); break;                  \
        case 2: SELECT_ENEMY_LAYOUT(field, table, 91, 12);                         \
        }                                                                          \
    } else if (currentStage <= 28)                                                 \
        manager->placements.field = &table[currentStage];                          \
    else {                                                                         \
        switch (stageLayout) {                                                     \
        default: SELECT_ENEMY_LAYOUT(field, table, 0, 12); break;                  \
        case 1: SELECT_ENEMY_LAYOUT(field, table, 55 - 19, 12); break;             \
        case 2: SELECT_ENEMY_LAYOUT(field, table, 91 - 19, 12);                    \
        }                                                                          \
    }

void loadStageItems(void *data)
{
    WorldItem *manager = (WorldItem *)data;
    StagePickup *entry;
    StageBundle *bundle;
    Vec4 pos;
    if (stageSignals & EndStage) {
        releaseWorldItem((Task *)data);
        return;
    }
    switch (manager->phase) {
    case 0:
        SELECT_PLACEMENTS(fixed, pickupLists)
        manager->placements.index = 0;
        ++manager->phase;
        break;
    case 1:
        if (manager->placements.index < manager->placements.fixed->count) {
            if ((entry = &manager->placements.fixed->entries[manager->placements.index])) {
                pos.x = FLOAT_COMPONENT(entry->x);
                pos.y = FLOAT_COMPONENT(entry->y);
                pos.z = FLOAT_COMPONENT(entry->z);
                pos.w = 1.0f;
                spawnStagePickup(&pos, entry->code);
            }
            ++manager->placements.index;
            break;
        }
        ++manager->phase;
        break;
    case 2:
        SELECT_PLACEMENTS(bundles, bundleLists)
        manager->placements.index = 0;
        ++manager->phase;
    case 3:
        if (manager->placements.index < manager->placements.bundles->count) {
            if ((bundle = &manager->placements.bundles->entries[manager->placements.index])) {
                pos.x = FLOAT_COMPONENT(bundle->x);
                pos.y = FLOAT_COMPONENT(bundle->y);
                pos.z = FLOAT_COMPONENT(bundle->z);
                pos.w = 1.0f;
                switch (bundle->code) {
                case ItemCodeBase + 35: case ItemCodeBase + 36:
                case ItemCodeBase + 38: case ItemCodeBase + 39:
                case ItemCodeBase + 45:
                    if (!inventoryStorage.players[0].stock[bundle->code - ItemCodeBase].count &&
                        !carriedCount(bundle->code, &loadouts[0]))
                        spawnBundle(&pos, bundle->code, bundle->count);
                    break;
                default:
                    spawnBundle(&pos, bundle->code, bundle->count);
                }
            }
            ++manager->placements.index;
            break;
        }
        ++manager->phase;
        break;
    case 4:
        ++manager->phase;
    case 5:
        manager->placements.ready = 1;
        ++manager->phase;
        break;
    case 6:
        releaseWorldItem((Task *)data);
    }
}
