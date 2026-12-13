#include "stage_items.h"

void dropLoadout(void *data)
{
    WorldItem *items = (WorldItem *)data;
    Vec4 locations[MaxCarriedTypes];
    WorldItem *item;
#define DROP_LOCATION(index, xPos, yPos, zPos) \
    locations[index].x = xPos;                 \
    locations[index].y = yPos;                 \
    locations[index].z = zPos;                 \
    locations[index].w = 1.0f
    DROP_LOCATION(0, 10460.0f, -3692.0f, -9714.0f);
    DROP_LOCATION(1, 11191.0f, -3702.0f, -10987.0f);
    DROP_LOCATION(2, 10209.0f, -3689.0f, -11790.0f);
    DROP_LOCATION(3, 9642.0f, -3702.0f, -11826.0f);
    DROP_LOCATION(4, 9561.0f, -3715.0f, -12013.0f);
    DROP_LOCATION(5, 12249.0f, -3512.0f, -10551.0f);
    DROP_LOCATION(6, 12253.0f, -3477.0f, -10406.0f);
#undef DROP_LOCATION

    if (items->scattered.size <= items->scattered.index || (stageSignals & EndStage)) {
        releaseWorldItem((Task *)data);
        return;
    }
    item = spawnBundle(&locations[items->scattered.index],
                       (unsigned short)items->scattered.codes[items->scattered.index],
                       (short)items->scattered.counts[items->scattered.index]);
    if (item)
        item->flags |= FromLoadout;
    ++items->scattered.index;
}

WorldItem *scatterLoadout(int player)
{
    WorldItem *group = 0;
    Loadout *bag;
    int number, total;
    group = (WorldItem *)allocateWorldItem(dropLoadout, dropLoadout, KeepItem | SkipItemModelRelease);
    if (group) {
        bag = &loadouts[player];
        group->scattered.size = 0;
        for (number = ItemCodeBase + 1; number <= ItemCodeBase + 59; ++number) {
            total = carriedCount(number, bag);
            if (total) {
                group->scattered.codes[group->scattered.size] = number;
                group->scattered.counts[group->scattered.size] = total;
                ++group->scattered.size;
                if (group->scattered.size >= MaxCarriedTypes)
                    break;
            }
        }
        bag->size = 1;
        group->scattered.index = 0;
    }
    return group;
}
