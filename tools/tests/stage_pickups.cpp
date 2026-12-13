#include "inventory.h"
#include "enemy_data.h"
#include "stage_items.h"
#include "stage_resources.h"

short currentStage, enemyLayout;
unsigned short stageLayout;

static int placementBank(int stage, int character, int layout)
{
    if ((!layout && !character) || (stage >= 10 && stage <= 28))
        return stage;
    int variant = character*3 + layout - 1;
    int slot = stage < 10 ? stage : stage - 19;
    return 31 + variant*12 + slot;
}

static void checkStagePickups()
{
    online = 1;
    host = 0;
    assert(!startStageItems());
    host = 1;
    auto *active = startStageItems();
    assert(active);
    stageSignals = EndStage;
    active->update(active);
    assert(!itemManager->count);
    host = online = stageSignals = 0;
    bool tested[127] = {};
    int pickups = 0, bundles = 0, suppressed = 0;
    for (int stocked : {0, 1, 2}) {
        inventoryStorage.players[0] = {};
        loadouts[0] = {};
        for (int id : {35, 36, 38, 39, 45}) {
            if (stocked == 1)
                inventoryStorage.players[0].stock[id].count = 1;
            if (stocked == 2)
                loadouts[0].slots[loadouts[0].size++] = {(short)id, 1, 0};
        }
        for (currentStage = 0; currentStage < 31; ++currentStage) {
            gameFlags = currentStage >= 10 && currentStage <= 27 ? SplitScreen : 0;
            for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
                for (enemyLayout = 0; enemyLayout < 3; ++enemyLayout) {
                    int bank = placementBank(currentStage, stageLayout, enemyLayout);
                    auto *fixed = pickupLists + bank;
                    auto *bag = bundleLists + bank;
                    if (!tested[bank]) {
                        tested[bank] = true;
                        pickups += fixed->count;
                        bundles += bag->count;
                    }
                    auto *task = startStageItems();
                    task->update(task);
                    assert(task->placements.fixed == fixed && task->phase == 1);
                    for (int i = 0; i < fixed->count; ++i) {
                        task->update(task);
                        auto *item = (WorldItem *)itemManager->first;
                        StagePickup &source = fixed->entries[i];
                        assert(item != task && item->category == source.code);
                        assert(item->position.x == source.x && item->position.y == source.y &&
                               item->position.z == source.z && item->position.w == 1);
                        releaseWorldItem(item);
                    }
                    task->update(task);
                    assert(task->phase == 2);
                    for (int i = 0; i < bag->count; ++i) {
                        roll = i%5;
                        task->update(task);
                        auto *item = (WorldItem *)itemManager->first;
                        StageBundle &source = bag->entries[i];
                        int id = source.code - ItemCodeBase;
                        if (stocked && (id == 35 || id == 36 || id == 38 || id == 39 || id == 45)) {
                            assert(item == task);
                            ++suppressed;
                            continue;
                        }
                        assert(item != task && item->category == ItemCodeBase + 53);
                        assert(item->position.x == source.x && item->position.y == source.y &&
                               item->position.z == source.z && item->position.w == 1);
                        assert(item->quantity == source.count + (id == 53 ? roll%2 : 0));
                        if (id != 53)
                            assert(item->contents == source.code);
                        else
                            assert(item->contents >= ItemCodeBase && item->contents < ItemCodeBase + 60);
                        releaseWorldItem(item);
                    }
                    task->update(task);
                    assert(task->placements.bundles == bag && task->phase == 4 && !task->placements.ready);
                    task->update(task);
                    assert(task->placements.ready && task->phase == 6);
                    task->update(task);
                    assert(!itemManager->count);
                }
            }
        }
    }
    for (bool reached : tested)
        assert(reached);
    assert(pickups == 569 && bundles == 366 && suppressed > 0);

    Vec4 position = {90, 20, 35, 1};
    gameFlags = stageLayout = enemyLayout = currentStage = 0;
    for (int id = 0; id < 60; ++id) {
        roll = 95;
        auto *item = spawnStagePickup(&position, ItemCodeBase + id);
        assert(bool(item->flags & KeepItem) == (id >= 49 && id <= 52));
        item->update(item);
        if (id == 1 || id == 8 || id == 15 || id == 16 || id == 28 ||
            (id >= 31 && id <= 40) || id == 42 || id == 47 || id == 54 || id == 55) {
            assert(!itemManager->count);
            continue;
        }
        assert(item->phase == 1 && item->update == setupStagePickup);
        auto action = id == 10 ? armMine : id == 41 ? placeTrap :
                      id == 49 || id == 52 ? landKey : updatePlacedItem;
        assert(item->action == action && bool(item->flags & ActiveItem) == (action == updatePlacedItem));
        item->update(item);
        assert(item->update == updateWorldItem && !item->phase && item->postAction == emptyTask);
        assert(item->alternate == (id == 49 ? drawWorldKey : drawWorldItem));
        assert(meshId == id && item->shadow.center.x == 90 && item->lighting.position.z == 35);
        if (id == 30) {
            auto *blade = (WorldItem *)itemManager->first;
            assert(blade->parentItem == item && itemManager->count == 2);
            releaseWorldItem(blade);
        }
        if (id == 56 || id == 57)
            assert(item->variant == (id == 56 ? 30 : 300));
        unregisterWorldItem(item);
        releaseWorldItem(item);
    }

    loadouts[0] = {};
    loadouts[1] = {};
    loadouts[1].size = 3;
    loadouts[1].slots[1] = {22, 2, 0};
    loadouts[1].slots[2] = {5, 6, 0};
    auto *group = scatterLoadout(1);
    assert(group->scattered.size == 2 && loadouts[1].size == 1);
    for (int id : {5, 22}) {
        group->update(group);
        auto *item = (WorldItem *)itemManager->first;
        assert(item->flags & FromLoadout);
        assert(item->contents == ItemCodeBase + id && item->quantity == (id == 5 ? 6 : 2));
        assert(item->position.x == (id == 5 ? 10460 : 11191));
        releaseWorldItem(item);
    }
    group->update(group);
    assert(!itemManager->count);

    ActorAttachment equipment = {};
    equipment.parentModel = &actor.lighting;
    actor.lighting.renderFlags = 0;
    auto *item = spawnEquipment(&equipment, &position, ItemCodeBase + 32);
    item->update(item);
    assert(item->position.x == 77 && item->lighting.position.z == 99 && actorBodyCount == 1);
    reserveEquipment(item, &actor);
    item->phase = 1;
    ++actor.action;
    item->update(item);
    assert(!item->phase && !(item->flags & ItemReserved));
    reserveEquipment(item, &actor);
    retireWorldItem(item);
    item->update(item);
    assert((actor.lighting.renderFlags & 0x80000000) && !actorBodyCount && !itemManager->count);
}
