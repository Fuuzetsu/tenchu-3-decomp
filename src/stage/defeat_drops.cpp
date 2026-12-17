#include "item_actions.h"
#include "item_loss.h"

// Each ordinary drop advances the heading by 40 degrees. The random
// direction is stored, but this version always advances the same way.
#define ADVANCE_DROP()                                                        \
    s.drops->heading = turnHeading(s.drops->heading, 0.69813174f);             \
    s.item->heading = s.drops->heading

int dropDefeatedInventory(Actor *actor)
{
    struct {
        CaltropGroup *trap;
        int id;
        WorldItem *item;
        DefeatDrops *drops;
        int money;
        int taken;
    } s;
    s.drops = &actor->drops;
    switch (s.drops->phase) {
    case 0:
        if (isPlayerActor(actor))
            return 1;
        s.drops->code = ItemCodeBase + 2;
        s.drops->heading = randomUnit() * 2 * 3.1415927f - 3.1415927f;
        s.drops->direction = randomBelow(2) ? 1.0f : -1.0f;
        ++s.drops->phase;
    case 1:
        if (actor->collectedFunds > 0) {
            s.money = (actor->collectedFunds >= 100) + 56;
            s.item = spawnItemVariant(actor, s.money, 5, (short)actor->collectedFunds);
            ADVANCE_DROP();
            actor->collectedFunds = 0;
            return 0;
        }
        ++s.drops->phase;
    case 2:
        if (actor->funds > 0) {
            // The second pile still tests collectedFunds, now normally zero.
            s.money = (actor->collectedFunds >= 100) + 56;
            s.item = spawnItemVariant(actor, s.money, 5, (short)actor->funds);
            ADVANCE_DROP();
            actor->funds = 0;
            return 0;
        }
        ++s.drops->phase;
    case 3:
        do {
            s.taken = takeItem(s.drops->code, &actor->bag);
            if (s.taken) {
                s.id = s.drops->code - ItemCodeBase;
                if (s.id == 8) {
                    s.trap = createCaltropGroup(actor, &actor->lighting, 7);
                    s.trap->released = 1;
                } else {
                    s.item = spawnItem(actor, s.id, 5);
                    ADVANCE_DROP();
                }
                return 0;
            }
            ++s.drops->code;
        } while (s.drops->code <= ItemCodeBase + 53);
        ++s.drops->phase;
    }
    return 1;
}

// The caller passes an equipment code too. Only the player slot is checked.
int skipEquipmentDrop(Actor *actor, int code)
{
    if (!actor)
        return 1;
    return 0;
}
