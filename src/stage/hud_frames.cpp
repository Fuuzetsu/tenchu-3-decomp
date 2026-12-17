#include "hud_frames.h"
#include "linkage.h"
#include "session_packet.h"

DATA_SECTION LoadoutFrame loadoutFrames[PlaybackFrames] = {};
DATA_SECTION ObjectiveFrame objectiveFrames[PlaybackFrames] = {};

void recordLoadout(void *task)
{
    ItemDisplay *display = (ItemDisplay *)task;
    LoadoutFrame *saved = &loadoutFrames[recordingFrame];
    int index, slot, limit;
    saved->cursor = display->bag->lastCursor;
    saved->selected = display->bag->selected;
    saved->previous = display->bag->previous;
    saved->size = display->bag->size;
    limit = display->bag->size;
    if (limit > MaxCarriedTypes)
        limit = MaxCarriedTypes;
    slot = display->bag->cursor;
    for (index = 0; index < limit; ++index) {
        saved->items[index] = (signed char)display->bag->slots[slot].item;
        if (++slot >= display->bag->size)
            slot = 0;
    }
    slot = display->bag->cursor;
    for (index = 0; index < limit; ++index) {
        saved->counts[index] = display->bag->slots[slot].count;
        if (++slot >= display->bag->size)
            slot = 0;
    }
    saved->extra = (signed char)extraItems[display->player].slots[0].item;
    saved->extra &= ~0x80;
    if (extraItems[display->player].size)
        saved->extra |= 0x80;
    if ((signed char)extraItems[display->player].slots[0].flags % 2 == 0) {
        // Even values keep the extra item visible.
    } else {
        saved->extra &= ~0x80;
    }
    if (display->bag->pickupTimer > 0 && !display->bag->pickupStatus)
        saved->cursor |= 0x10;
}

void playLoadout(void *task, int *pickup)
{
    ItemDisplay *display = (ItemDisplay *)task;
    LoadoutFrame *saved = &loadoutFrames[viewPlaybackFrame];
    int index, limit;
    display->bag->lastCursor = saved->cursor & 15;
    display->bag->selected = saved->selected;
    display->bag->previous = saved->previous;
    display->bag->size = saved->size;
    limit = display->bag->size;
    if (limit > MaxCarriedTypes)
        limit = MaxCarriedTypes;
    for (index = 0; index < limit; ++index) {
        display->bag->slots[index].item = saved->items[index];
        display->bag->slots[index].count = saved->counts[index];
    }
    extraItems[display->player].slots[0].item = saved->extra & 0x7f;
    extraItems[display->player].size = (saved->extra & 0x80) >> 7;
    *pickup = (saved->cursor & 0xf0) >> 4;
}

void recordObjective(void *task)
{
    ClearEvent *state = (ClearEvent *)task;
    ObjectiveFrame *entry = &objectiveFrames[recordingFrame];
    switch (currentStage) {
    case 20:
        entry->total = 0;
        entry->value = state->timeLeft;
        break;
    case 22:
        entry->total = 0;
        entry->value = state->secondCount;
        break;
    case 23:
        entry->total = state->firstCount + state->secondCount;
        entry->value = state->timeLeft;
        break;
    }
}

void playObjective(void *task)
{
    ClearEvent *state = (ClearEvent *)task;
    ObjectiveFrame *entry = &objectiveFrames[viewPlaybackFrame];
    switch (currentStage) {
    case 20:
        state->timeLeft = entry->value;
        break;
    case 22:
        state->secondCount = (short)entry->value;
        state->flashTime = 0;
        break;
    case 23:
        state->firstCount = entry->total;
        state->secondCount = 0;
        state->timeLeft = entry->value;
        state->flashTime = 0;
        break;
    }
}

void sendObjectiveSignal(unsigned char result)
{
    switch (result) {
    case 1: queueSessionSignal(0x2000); break;
    case 2: queueSessionSignal(0x4000); break;
    case 3: queueSessionSignal(0x8000); break;
    }
}

unsigned char readObjectiveSignal()
{
    if (sessionSignals() & 0x2000) {
        clearSessionSignal(0x2000);
        return 1;
    }
    if (sessionSignals() & 0x4000) {
        clearSessionSignal(0x4000);
        return 2;
    }
    if (sessionSignals() & 0x8000) {
        clearSessionSignal(0x8000);
        return 3;
    }
    return 0;
}
