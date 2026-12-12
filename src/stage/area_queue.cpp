#include "area_loading.h"
#include "screen.h"

// The first and last entries are permanent sentinels. An unused
// link is -1. The links, slot and area all fit in signed bytes.
AreaRequest areaQueue[16];

void resetAreaQueue()
{
    int index;
    areaQueue[0].previous = -1;
    areaQueue[0].next = 15;
    for (index = 1; index < 15; ++index) {
        areaQueue[index].previous = -1;
        areaQueue[index].next = -1;
    }
    areaQueue[15].previous = 0;
    areaQueue[15].next = -1;
}

// For a given mesh slot, keep a duplicate in place but unlink a
// superseded request so that the new one can go to the tail.
signed char replaceAreaRequest(signed char slot, signed char area)
{
    int index, nextLink, back;
    index = areaQueue[0].next;
    for (;;) {
        if (areaQueue[index].next == -1)
            break;
        if (areaQueue[index].slot == slot) {
            if (areaQueue[index].area == area)
                return 0;
            back = areaQueue[index].previous;
            nextLink = areaQueue[index].next;
            areaQueue[back].next = (signed char)nextLink;
            areaQueue[nextLink].previous = (signed char)back;
            areaQueue[index].previous = -1;
            areaQueue[index].next = -1;
            break;
        }
        index = areaQueue[index].next;
    }
    return 1;
}

void queueArea(signed char slot, signed char area)
{
    int index, previous;
    if (!replaceAreaRequest(slot, area))
        return;
    for (index = 1; index < 15; ++index) {
        if (areaQueue[index].previous == -1)
            break;
    }
    if (index >= 15)
        return;
    previous = areaQueue[15].previous;
    areaQueue[index].previous = (signed char)previous;
    areaQueue[index].next = 15;
    areaQueue[index].slot = slot;
    areaQueue[index].area = area;
    areaQueue[previous].next = (signed char)index;
    areaQueue[15].previous = (signed char)index;
}

signed char popArea()
{
    int index, nextLink;
    if (displayFlags & 0x400000)
        return -1;
    if (areaQueue[0].next == 15)
        return -1;
    index = areaQueue[0].next;
    nextLink = areaQueue[index].next;
    areaQueue[index].previous = -1;
    areaQueue[index].next = -1;
    areaQueue[0].next = (signed char)nextLink;
    areaQueue[nextLink].previous = 0;
    return areaQueue[index].area;
}

signed char areaQueueEmpty()
{
    if (areaQueue[0].next == 15)
        return 1;
    return 0;
}
