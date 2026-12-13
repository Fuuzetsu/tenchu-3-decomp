#include "inventory.h"
#include "items.h"

void addReward(int player, Reward *rewards, short item, signed char count)
{
    for (int i = 0; i < 13; ++i) {
        if (rewards->item == item || !rewards->item)
            break;
        ++rewards;
    }
    // Preserve the fallthrough at the end of a full list, as well as the
    // signed byte conversion before the comparison.
    signed char space = itemLimits[item].stockLimit
                      - inventoryStorage.players[player].stock[item].count - rewards->count;
    if (space < count)
        count = space;
    if (count) {
        rewards->item = item;
        rewards->count += count;
    }
}
