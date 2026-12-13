#include "health_display.h"
#include "controller.h"
#include "linkage.h"

DATA_SECTION HealthList pendingHealth = {};
DATA_SECTION HealthList healthLists[2] = {};
DATA_SECTION HealthFrame healthFrames[PlaybackFrames] = {};

void recordHealthDisplay(int player, Actor *actor, int extended, unsigned flags)
{
    HealthFrame *frame = &healthFrames[recordingFrame];
    if (frame->count >= 4)
        return;
    if (!actor->playerIndex) {
        frame->actors[frame->count] = 0x80;
        frame->flags[frame->count] = (extended ? 0x40 : 0) | player | (flags ? 0x80 : 0);
    } else if (actor->playerIndex == 1) {
        frame->actors[frame->count] = 0x40;
        frame->flags[frame->count] = (extended ? 0x40 : 0) | player | (flags ? 0x80 : 0);
    } else {
        frame->actors[frame->count] = (unsigned char)actor->actorIndex;
        frame->flags[frame->count] = (extended ? 0x40 : 0) | player | (flags ? 0x80 : 0);
    }
    ++frame->count;
}

void playHealthDisplays()
{
    HealthFrame *events = &healthFrames[viewPlaybackFrame];
    Actor *actor;
    int active, effect, number;
    for (number = 0; number < events->count; ++number) {
        if (events->actors[number] & 0x80)
            actor = playerActors[0];
        else if (events->actors[number] & 0x40)
            actor = playerActors[1];
        else
            actor = stageActors.actors[events->actors[number] & 15];
        active = events->flags[number] & 0x40 ? 1 : 0;
        effect = events->flags[number] & 0x80 ? 1 : 0;
        if (actor)
            queueHealthDisplay(events->flags[number] & 15, actor, active, effect);
    }
}

void queueHealthDisplay(int mode, Actor *actor, int extended, unsigned flags)
{
    unsigned i;
    unsigned destination = pendingHealth.count;
    HealthEntry *entry;
    if (onlineSessionActive() && isSessionHost() && mode == 1) {
        recordHealthDisplay(mode, actor, extended, flags);
        return;
    }
    if (pendingHealth.count < 10) {
        for (i = 0; i < pendingHealth.count; ++i) {
            if (actor->actorIndex == pendingHealth.entries[i].actorIndex) {
                if (mode != pendingHealth.entries[i].player)
                    mode = 2;
                destination = i;
                break;
            }
        }
        entry = &pendingHealth.entries[destination];
        entry->previous = truncateFloat(actor->previousHealth);
        entry->current = extended ? (short)truncateFloat(actor->health) : 0;
        entry->maximum = truncateFloat(actor->maxHealth);
        entry->duration = extended ? 360 : 180;
        entry->actorIndex = actor->actorIndex;
        entry->delay = 30;
        entry->intensity = 255;
        entry->player = mode;
        if (flags & 1) {
            entry->flags = 1;
            entry->pulse = 0;
            if (flags & 32)
                entry->flags |= 32;
        } else {
            entry->flags = 0;
        }
        if (i == pendingHealth.count)
            ++pendingHealth.count;
    }
}

void shareHealthDisplays()
{
    unsigned entry, j;
    for (entry = 0; entry < pendingHealth.count; ++entry) {
        if (pendingHealth.entries[entry].player == 1) {
            for (j = 0; j < healthLists[0].count; ++j) {
                if (healthLists[0].entries[j].actorIndex == pendingHealth.entries[entry].actorIndex) {
                    pendingHealth.entries[entry].player = 2;
                    break;
                }
            }
        } else if (pendingHealth.entries[entry].player == 0) {
            for (j = 0; j < healthLists[1].count; ++j) {
                if (healthLists[1].entries[j].actorIndex == pendingHealth.entries[entry].actorIndex) {
                    pendingHealth.entries[entry].player = 2;
                    break;
                }
            }
        }
    }
}
