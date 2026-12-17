#include "defeat.h"

float healthBeforeChange[2], healthAfterChange[2];
static short pileValue[2];

WorldItem *spawnItemVariant(Actor *owner, int id, int mode, short variant)
{
    assert(owner == &first && (id == 56 || id == 57) && mode == 5 && spawned < 2);
    pileValue[spawned] = variant;
    return spawnItem(owner, id, mode);
}

static void defeatDrops()
{
    for (int amount : {99, 100}) {
        reset();
        spawned = 0;
        scattered.released = 0;
        first.bag.selected = -1;
        for (int id : {53, 1, 8, 2, 54})
            first.bag.slots[first.bag.size++] = {(short)id, (unsigned char)(id == 2 ? 2 : 1), 0};
        first.collectedFunds = amount;
        first.funds = 500;
        assert(dropDefeatedInventory(&player));
        assert(!spawned && !player.drops.phase);
        scriptDraws({{2, amount % 2}});
        assert(!dropDefeatedInventory(&first));
        assert(first.drops.phase == 1 && !first.collectedFunds && first.funds == 500);
        assert(spawned == 1 && pileValue[0] == amount);
        assert(dropped[0].category == (amount < 100 ? 10056 : 10057));
        assert(!dropDefeatedInventory(&first) && !first.funds);
        assert(spawned == 2 && dropped[1].category == 10056 && pileValue[1] == 500);
        for (int count = 1; count >= 0; --count) {
            assert(!dropDefeatedInventory(&first));
            assert(carriedCount(10002, &first.bag) == count);
            assert(dropped[spawned - 1].category == 10002);
        }
        assert(!dropDefeatedInventory(&first) && scattered.released && spawned == 4);
        assert(!dropDefeatedInventory(&first) && spawned == 5 && dropped[4].category == 10053);
        assert(dropDefeatedInventory(&first) && first.drops.phase == 4);
        assert(first.bag.size == 2 && carriedCount(10001, &first.bag) && carriedCount(10054, &first.bag));
        for (int i = 0; i < spawned; ++i) {
            float expected = (90 + 40 * (i + 1)) * pi / 180;
            assert(std::fabs(wrapAngle(dropped[i].heading - expected)) < 0.00001f);
        }
        assert(dropDefeatedInventory(&first) && spawned == 5);
    }
    assert(skipEquipmentDrop(nullptr, 10032) && !skipEquipmentDrop(&player, 10047));
}

static void stageDefeat()
{
    for (auto *actor : {&player, &first}) {
        reset();
        ActorAttachment weapon = {};
        weapon.lighting.highlighted = 1;
        actor->attachment = &weapon;
        actor->action = 80;
        actor->stageResponse = 1;
        actor->updateAction = stageDefeatAction;
        actor->updateAction(actor);
        assert(!actor->phase && actor->health == 100);
        actor->stageResponse = 2;
        actor->lighting.renderFlags = 0x300000;
        healthAfterChange[0] = 64;
        if (actor == &first)
            actor->lighting.modelId = 15;
        actor->updateAction(actor);
        assert(actor->phase == 1 && actor->updateAction == removeDefeatedActor);
        assert((actor->flags & ActorDetached) && (actor->combatFlags & ForceInactiveArea));
        assert(!actor->health && actor->previousHealth == 100 && actor->lastAttacker == actor);
        assert(!weapon.lighting.highlighted && actor->stateFlags == 0x8000);
        if (actor == &player) {
            assert(!healthAfterChange[0] && healthBeforeChange[0] == 64 && !playerBodies[0]);
            assert(!actor->lighting.renderFlags && !healthCalls);
        } else {
            assert(actor->lighting.renderFlags == 0x300000 && healthCalls == 1);
        }
        actor->updateAction(actor);
        assert(actor->previousHealth == 100);
    }
}
