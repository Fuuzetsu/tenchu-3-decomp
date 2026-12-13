#include "item_actions.h"
#include "item_loss.h"
#include "stealth.h"

void dropLostItems(void *data)
{
    LostItems *task = (LostItems *)data;
    unsigned short code;
    CaltropGroup *trap;
    WorldItem *item;
    if (stageSignals & EndStage)
        task->phase = 100;
    switch (task->phase) {
    case 0:
        task->nextItem = 0;
        ++task->phase;
    case 1:
        task->delay = randomBelow(5);
        ++task->phase;
    case 2:
        if (--task->delay > 0)
            break;
        ++task->phase;
    case 3:
        if (task->count > task->nextItem) {
            code = task->codes[task->nextItem];
            if (takeItem(code, &task->actor->bag)) {
                if (code == 10008) {
                    trap = createCaltropGroup(task->actor, &task->actor->lighting, 7);
                    trap->released = 1;
                } else {
                    item = spawnItem(task->actor, code - ItemCodeBase, 7);
                    item->heading = wrapAngle(randomUnit() * 2 * 3.1415927f - 3.1415927f);
                }
                ++task->nextItem;
                task->phase = 1;
                break;
            }
        }
    case 100:
        destroyTask((Task *)data);
    }
}

int tryLoseItems(Actor *actor)
{
    unsigned short chosenCodes[4], priorities[4];
    int stored = 0, idx, capacity;
    unsigned short priority, k;
    LostItems *items;
    if (!isPlayerActor(actor))
        return 0;
    if (actor->type->character == 100)
        return 0;
    if (randomBelow(320) > 10)
        return 0;
    capacity = randomBelow(3) + 1;
    for (k = 10003; k <= 10059; ++k) {
        if (k >= 10053 && k <= 10057)
            continue;
        if (carriedCount(k, &actor->bag)) {
            switch (k) {
            default:
                priority = 50;
                break;
            case 10003: case 10009: case 10010: case 10011:
                priority = 100;
                break;
            case 10000: case 10001: case 10002: case 10007: case 10018:
            case 10021: case 10022: case 10031: case 10032: case 10033:
            case 10034: case 10035: case 10036: case 10037: case 10038:
            case 10039: case 10040: case 10044: case 10045: case 10047:
            case 10049: case 10050: case 10052: case 10056: case 10057:
            case 10058: case 10059:
                priority = 0;
            }
            if (!priority)
                continue;
            if (stored < capacity) {
                chosenCodes[stored] = k;
                priorities[stored] = randomBelow(priority);
                ++stored;
            } else {
                idx = randomBelow(capacity);
                priority = randomBelow(priority);
                if (priorities[idx] < priority) {
                    chosenCodes[idx] = k;
                    priorities[idx] = priority;
                }
            }
        }
    }
    if (stored) {
        items = (LostItems *)createTask(dropLostItems, 9350, sizeof(LostItems), "dropItm");
        if (items) {
            items->alternate = destroyOnStageEnd;
            for (k = 0; k < stored; ++k) {
                items->codes[k] = chosenCodes[k];
                items->scores[k] = priorities[k];
            }
            items->count = stored;
            items->actor = actor;
            items->phase = 0;
        }
    }
    return 1;
}
