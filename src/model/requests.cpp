#include "linkage.h"
#include "loadout.h"
#include "model_draw.h"
#include "save.h"
#include "screen.h"
#include "settings.h"
#include "stage_resources.h"

DATA_SECTION int loadingRequests = 0;
DATA_SECTION int playerModels[3] = {2, 6, 9};
extern ModelRequest previousRequests[];

int releaseUnusedModels(const ModelRequest *list)
{
    int i, entry;
    int released;
    // The Xbox build bypasses this scan, but the loop body is still emitted.
    // The empty check retains the compiler's register order in the unreachable body.
    if (previousRequests[0].slot) {}
    return 0;
    released = 1;
    for (i = 0; previousRequests[i].slot != RequestEnd; ++i) {
        for (entry = 0; list[entry].slot != RequestEnd; ++entry) {
            if (previousRequests[i].slot == list[entry].slot)
                break;
        }
        if (list[entry].slot == RequestEnd)
            released *= releaseModelResource(previousRequests[i].slot);
    }
    return released;
}

int releaseModelRequests(const ModelRequest *list)
{
    int released = 1;
    while (1) {
        if (list->slot == RequestEnd)
            return released;
        released *= releaseModelResource(list->slot);
        ++list;
    }
    return released;
}

// At the cap the sentinel overwrites the last entry, leaving 22 usable slots.
void mergeModelRequests(ModelRequest *dest, const ModelRequest *left, const ModelRequest *right)
{
    int count = 0;
    for (; left->slot != RequestEnd || right->slot != RequestEnd; ++dest) {
        if (left->slot == right->slot) {
            dest->slot = left->slot;
            dest->flags = left->flags & right->flags;
            ++left;
            ++right;
        } else if (left->slot < right->slot) {
            dest->slot = left->slot;
            dest->flags = left->flags;
            ++left;
        } else {
            dest->slot = right->slot;
            dest->flags = right->flags;
            ++right;
        }
        ++count;
        if (count >= 23)
            break;
    }
    dest->slot = RequestEnd;
    dest->flags = RequestEnd;
}

#define LOAD_AS(source, target)                                                  \
    if (loadModelAs(load, source, target, list->flags))                          \
        ++load->request;                                                          \
    return 0

int loadModelRequests(StageLoad *load, const ModelRequest *list)
{
    int slot;
    if (!loadingRequests) {
        releaseUnusedModels(list);
        ++loadingRequests;
    }
    list += load->request;
    if (list->slot == RequestEnd) {
        loadingRequests = 0;
        load->request = 0;
        return 1;
    }
    slot = list->slot;
    if (!(gameFlags & SplitScreen)) {
        if (slot == 2 && playerModels[stageLayout] == 2) {
            if (playerHasItem(0, 10021)) {
                LOAD_AS(0, 2);
            }
            if (!(progress.flags[1] & 1)) {
                LOAD_AS(1, 2);
            }
        } else if (slot == 6 && playerModels[stageLayout] == 6) {
            if (playerHasItem(0, 10021)) {
                LOAD_AS(5, 6);
            }
        } else if (slot == 9) {
            if (!gameLanguage) {
                LOAD_AS(8, slot);
            }
        } else if (slot == 11) {
            if (!gameLanguage) {
                LOAD_AS(10, slot);
            }
        } else if (slot == 52) {
            if (!gameLanguage) {
                LOAD_AS(51, slot);
            }
        } else if (slot == 39) {
            if (!gameLanguage) {
                LOAD_AS(38, slot);
            }
        } else if (slot == 3 && playerModels[stageLayout] == 2) {
            LOAD_AS(2, slot);
        } else if (slot == 3 && playerModels[stageLayout] == 9) {
            LOAD_AS(4, slot);
        }
    } else {
        if (slot == 2 && !(progress.flags[1] & 1)) {
            LOAD_AS(1, 2);
        }
        if (slot == 9 && !gameLanguage) {
            LOAD_AS(8, slot);
        }
        if (slot == 52 && !gameLanguage) {
            LOAD_AS(51, slot);
        }
        if (slot == 39 && !gameLanguage) {
            LOAD_AS(38, slot);
        }
    }
    if (loadModelSlot(load, list->slot, list->flags))
        ++load->request;
    return 0;
}
