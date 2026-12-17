#include "world_packet.h"
#include "block_pool.h"
#include "recorded_frame.h"
#include "scene_actor.h"
#include "sound_frame.h"

extern "C" void *memcpy(void *out, const void *in, unsigned size);

enum EventType { Rotated, Item, Full, Brief, Sound };

struct RankedEvent {
    int frame, type, index;
    float distanceSquared;
};

struct EventPosition {
    float x, y, z;
};

struct EventCounts {
    int rotated[4], full[4], items[4], brief[4];
};
struct EventLimits {
    int rotated, full, items, brief, sounds;
};

#define RANK(typeId, xPos, yPos, zPos)                                    \
    queue[inserted].type = typeId;                                        \
    queue[inserted].frame = step;                                         \
    queue[inserted].index = j;                                            \
    diff.x = (float)xPos - playerPosition.x;                              \
    diff.y = (float)-yPos - playerPosition.y;                             \
    diff.z = (float)zPos - playerPosition.z;                              \
    queue[inserted].distanceSquared =                                     \
        diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;              \
    ++inserted

#define RANK_GROUP(typeId, group, start, length, field)                        \
    for (j = 0; j < record->length; ++j) {                                     \
        RANK(typeId, record->group[record->start + j].field[0],                \
             record->group[record->start + j].field[1],                        \
             record->group[record->start + j].field[2]);                       \
    }

#define BUDGET(group, size)                        \
    if (++limits.group > 15)                       \
        continue;                                  \
    if (available - size > 0) {                    \
        available -= size;                         \
        ++limit;                                   \
    }

#define COPY_EVENTS(typeId, group, start, size)                                   \
    counts.group[step] = 0;                                                       \
    for (j = 0; j < limit; ++j) {                                                 \
        if (queue[j].type == typeId && queue[j].frame == step) {                  \
            record = &effectFrames[eventReadFrame + queue[j].frame];              \
            memcpy(&body->records[worldRecordBytes],                              \
                   &record->group[record->start + queue[j].index], size);         \
            ++counts.group[step];                                                 \
            worldRecordBytes += size;                                             \
        }                                                                         \
    }

#define SET_COUNTS(dest, group)                   \
    dest.first = counts.group[0];                 \
    dest.second = counts.group[1];                \
    dest.third = counts.group[2];                 \
    dest.fourth = counts.group[3]

int sendWorldFrames()
{
    Actor *guest;
    int j;
    EventPosition diff;
    WorldSound *voice;
    int available, limit;
    RankedEvent *queue;
    int numEvents;
    WorldUpdate *body = (WorldUpdate *)worldPacket.data();
    EventLimits limits;
    RecordedFrame *record;
    EventCounts counts;
    int exchanged, step;
    RankedEvent temp;
    int sent;
    EventPosition playerPosition;
    int inserted;

    for (step = 0, numEvents = 0; step < InputBatchSize; ++step) {
        record = &effectFrames[eventReadFrame + step];
        numEvents += record->rotatedCount;
        numEvents += record->longCount;
        numEvents += record->itemCount;
        numEvents += record->shortCount;
        numEvents += soundFrames[eventReadFrame + step].count;
    }
    resourcePool.allocate((void **)&queue, numEvents * sizeof(RankedEvent));
    for (step = 0, inserted = 0; step < InputBatchSize; ++step) {
        record = &effectFrames[eventReadFrame + step];
        if (!jointPlayback) {
            if (playerActors[1]) {
                playerPosition.x = FLOAT_COMPONENT(playerActors[1]->stagePosition.x);
                playerPosition.y = -playerActors[1]->stagePosition.y;
                playerPosition.z = FLOAT_COMPONENT(playerActors[1]->stagePosition.z);
            } else {
                playerPosition.x = 0.0f;
                playerPosition.y = 0.0f;
                playerPosition.z = 0.0f;
            }
        } else {
            guest = jointPlayer(1);
            if (guest) {
                playerPosition.x = FLOAT_COMPONENT(guest->lighting.position.x);
                playerPosition.y = -guest->lighting.position.y;
                playerPosition.z = FLOAT_COMPONENT(guest->lighting.position.z);
            } else {
                playerPosition.x = 0.0f;
                playerPosition.y = 0.0f;
                playerPosition.z = 0.0f;
            }
        }
        RANK_GROUP(Rotated, rotated, rotatedStart, rotatedCount, position)
        RANK_GROUP(Full, full, longStart, longCount, value)
        RANK_GROUP(Item, items, itemStart, itemCount, position)
        RANK_GROUP(Brief, brief, shortStart, shortCount, value)
        for (j = 0; j < soundFrames[eventReadFrame + step].count; ++j) {
            RANK(Sound, soundFrames[eventReadFrame + step].x[j],
                 soundFrames[eventReadFrame + step].y[j], soundFrames[eventReadFrame + step].z[j]);
        }
    }

    exchanged = 1;
    for (step = 0; step < numEvents; ++step) {
        exchanged = 0;
        for (j = 0; j < numEvents - 1; ++j) {
            if (queue[j].distanceSquared > queue[j + 1].distanceSquared) {
                temp = queue[j];
                queue[j] = queue[j + 1];
                queue[j + 1] = temp;
                exchanged = 1;
            }
        }
    }
    available = sizeof(body->records) - worldRecordBytes;
    limits.rotated = limits.full = limits.items = limits.brief = limits.sounds = 0;
    for (step = 0, limit = 0; step < numEvents; ++step) {
        switch (queue[step].type) {
        case Rotated: BUDGET(rotated, 16); break;
        case Full: BUDGET(full, 16); break;
        case Item: BUDGET(items, 8); break;
        case Brief: BUDGET(brief, 8); break;
        case Sound: BUDGET(sounds, 8); break;
        }
    }

    // The retail sender uses the resulting count as a prefix length.
    for (step = 0; step < InputBatchSize; ++step) {
        COPY_EVENTS(Rotated, rotated, rotatedStart, sizeof(RotatedItem))
        COPY_EVENTS(Full, full, longStart, sizeof(LongEffect))
        COPY_EVENTS(Item, items, itemStart, sizeof(PackedItem))
        COPY_EVENTS(Brief, brief, shortStart, sizeof(ShortEffect))
    }
    SET_COUNTS(body->rotated, rotated);
    SET_COUNTS(body->full, full);
    SET_COUNTS(body->items, items);
    SET_COUNTS(body->brief, brief);
    for (step = 0; step < InputBatchSize; ++step) {
        counts.rotated[step] = 0;
        for (j = 0; j < limit; ++j) {
            if (queue[j].type == Sound && queue[j].frame == step) {
                voice = (WorldSound *)&body->records[worldRecordBytes];
#define SOUNDS soundFrames[eventReadFrame + queue[j].frame]
                voice->id = SOUNDS.id[queue[j].index];
                voice->x = SOUNDS.x[queue[j].index];
                voice->y = SOUNDS.y[queue[j].index];
                voice->z = SOUNDS.z[queue[j].index];
#undef SOUNDS
                ++counts.rotated[step];
                worldRecordBytes += sizeof(WorldSound);
            }
        }
    }
    SET_COUNTS(body->sounds, rotated);
    resourcePool.release((void **)&queue);
    worldPacket.setPayloadLength(worldRecordBytes + sizeof(*body) - sizeof(body->records));
    if (sessionHost) {
        SessionAddress address(guestAddress, 1000);
        sent = sendSessionPacket(&worldPacket, address.get());
    } else {
        SessionAddress address(hostAddress, 1000);
        sent = sendSessionPacket(&worldPacket, address.get());
    }
    worldSequence += InputBatchSize;
    return 1;
}
