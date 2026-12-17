#include "loadout.h"

int useSelectedItem(int state, Loadout *bag)
{
    unsigned short item;
    int result;

    if (bag->selected == -1)
        return -1;
    item = bag->slots[bag->selected].item;

    // Only the first matching player-state test applies.
    if (state & 8) {
        if (itemDefaults[item].flags & 4)
            return -1;
    } else if (state & 0x20000000) {
        if (itemDefaults[item].flags & 8)
            return -1;
    } else if (state & 0x40000000) {
        if (itemDefaults[item].flags & 0x10)
            return -1;
    } else if (state & 0x08000000) {
        if (itemDefaults[item].flags & 0x20)
            return -1;
    } else if (state & 0x800 || state & 0x200000) {
        return -1;
    }
    if (bag->pending & 0xc0)
        return -1;

    result = bag->stageAction(item);
    if (result != -1) {
        if (result == 1) {
            bag->pending |= 0x40;
            bag->pending |= (signed char)item;
            return -1;
        }
        if (result == 0)
            return -1;
    } else {
        if (itemDefaults[item].flags & RequiresStageAction)
            return -1;
        if (itemDefaults[item].flags & ExchangeEquipment) {
            result = bag->slots[bag->selected].item;
            bag->slots[bag->selected].item = bag->equipped - ItemCodeBase;
            bag->equipped = result + ItemCodeBase;
            if (!(itemDefaults[bag->slots[bag->selected].item].flags & Reusable))
                takeItem(bag->slots[bag->selected].item + ItemCodeBase, bag);
            return bag->equipped;
        }
    }

    result = bag->slots[bag->selected].item;
    if (!(itemDefaults[item].flags & Reusable)) {
        --bag->slots[bag->selected].count;
        if (!bag->slots[bag->selected].count) {
            --bag->size;
            for (item = bag->selected; item < bag->size; ++item) {
                bag->slots[item].item = bag->slots[item + 1].item;
                bag->slots[item].count = bag->slots[item + 1].count;
                bag->slots[item].radius = bag->slots[item + 1].radius;
            }
            if (bag->cursor >= bag->size)
                bag->cursor = 0;
            bag->previous = bag->selected;
            bag->selected = -1;
        }
    }
    return result + ItemCodeBase;
}

int consumeItem(int code, Loadout *bag)
{
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < bag->size; ++i) {
        if (code == bag->slots[i].item)
            break;
    }
    if (i >= bag->size)
        return 0;

    if (!(itemDefaults[code].flags & Reusable)) {
        --bag->slots[i].count;
        if (!bag->slots[i].count) {
            --bag->size;
            for (; i < bag->size; ++i) {
                bag->slots[i].item = bag->slots[i + 1].item;
                bag->slots[i].count = bag->slots[i + 1].count;
                bag->slots[i].radius = bag->slots[i + 1].radius;
            }
            bag->previous = bag->selected;
            bag->selected = -1;
        }
    }
    return 1;
}

void discardItem(int code, Loadout *bag)
{
    int i;
    if (code == -1) {
        bag->size = 0;
        return;
    }
    code -= ItemCodeBase;
    // The original search checks only for a nonempty list. If the item
    // is missing it can read beyond the end before reaching the guard.
    for (i = 0; bag->size; ++i) {
        if (code == bag->slots[i].item)
            break;
    }
    if (i >= bag->size)
        return;
    --bag->size;
    for (; i < bag->size; ++i) {
        bag->slots[i].item = bag->slots[i + 1].item;
        bag->slots[i].count = bag->slots[i + 1].count;
        bag->slots[i].radius = bag->slots[i + 1].radius;
    }
}

int addItem(int code, Loadout *bag, int count)
{
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < bag->size; ++i) {
        if (bag->slots[i].item == code) {
            if (bag->slots[i].count >= MaxStack)
                return 0;
            if (code == 33)
                bag->slots[i].count += 3;
            else
                bag->slots[i].count += count;
            if (bag->slots[i].count >= MaxStack)
                bag->slots[i].count = MaxStack;
            return 1;
        }
    }
    if (bag->size >= MaxCarriedTypes)
        return 0;
    bag->slots[i].item = code;
    if (code == 33)
        bag->slots[i].count = 3;
    else
        bag->slots[i].count = count;
    bag->slots[i].radius = 0x10;
    ++bag->size;
    return 1;
}

int takeItem(int code, Loadout *bag)
{
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < bag->size; ++i) {
        if (code == bag->slots[i].item)
            break;
    }
    if (i >= bag->size)
        return 0;

    --bag->slots[i].count;
    if (!bag->slots[i].count) {
        --bag->size;
        for (; i < bag->size; ++i) {
            bag->slots[i].item = bag->slots[i + 1].item;
            bag->slots[i].count = bag->slots[i + 1].count;
            bag->slots[i].radius = bag->slots[i + 1].radius;
        }
        if (bag->selected != -1 && bag->selected >= bag->size) {
            if (bag->slots[bag->selected - 1].item != bag->slots[bag->selected].item) {
                bag->previous = bag->selected;
                bag->selected = -1;
            } else {
                bag->previous = 0x7f;
                --bag->selected;
                bag->lastCursor = bag->selected;
            }
        }
    }
    return 1;
}

int carriedCount(int code, Loadout *bag)
{
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < bag->size; ++i) {
        if (code == bag->slots[i].item)
            break;
    }
    if (i >= bag->size)
        return 0;
    return bag->slots[i].count;
}

int canCarryItem(int code, Loadout *bag)
{
    if (bag->equipped == code &&
        (bag->equipped == ItemCodeBase + 32 || bag->equipped == ItemCodeBase + 47))
        return 0;

    code -= ItemCodeBase;
    for (int i = 0; i < bag->size; ++i) {
        if (bag->slots[i].item == code) {
            if (bag->slots[i].count >= MaxStack)
                return 0;
            if (code == 32 || code == 47)
                return 0;
            return 1;
        }
    }
    if (bag->size >= MaxCarriedTypes)
        return 0;
    return 1;
}

void restoreItem(int code, Loadout *bag)
{
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < bag->size; ++i) {
        if (bag->slots[i].item == code) {
            if (!(itemDefaults[code].flags & Reusable))
                ++bag->slots[i].count;
            return;
        }
    }
    for (i = bag->size; i > bag->previous; --i) {
        bag->slots[i].item = bag->slots[i - 1].item;
        bag->slots[i].count = bag->slots[i - 1].count;
        bag->slots[i].radius = bag->slots[i - 1].radius;
    }
    ++bag->size;
    bag->slots[bag->previous].item = code;
    bag->slots[bag->previous].count = 1;
    bag->slots[bag->previous].radius = 0x10;
    bag->lastCursor = bag->previous;
    bag->selected = bag->lastCursor;
    bag->previous = 0x7f;
}
