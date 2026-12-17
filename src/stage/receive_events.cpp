#include "world_packet.h"
#include "recorded_frame.h"
#include "sound_frame.h"

extern "C" void *memset(void *out, int value, unsigned size);
extern "C" void *memcpy(void *out, const void *in, unsigned size);

#define EXPAND(dest, group) \
    dest[0] = world.group.first; \
    dest[1] = world.group.second; \
    dest[2] = world.group.third; \
    dest[3] = world.group.fourth

void receiveWorldEvents(WorldUpdate world)
{
    int k;
    WorldSound *audio;
    RecordedFrame *record;
    EventCounts amounts;
    int f;
    memset(&effectFrames[eventWriteFrame], 0, InputBatchSize * sizeof(RecordedFrame));
    memset(&soundFrames[recordingFrame], 0, InputBatchSize * sizeof(SoundFrame));
    EXPAND(amounts.rotated, rotated);
    EXPAND(amounts.full, full);
    EXPAND(amounts.items, items);
    EXPAND(amounts.brief, brief);
    for (f = 0; f < InputBatchSize; ++f) {
        record = &effectFrames[eventWriteFrame + f];
        record->rotatedStart = 0;
        record->rotatedCount = amounts.rotated[f];
        record->longStart = record->rotatedCount;
        record->longCount = amounts.full[f];
        record->itemStart = (record->longStart + record->longCount) * 2;
        record->itemCount = amounts.items[f];
        record->shortStart = record->itemStart + record->itemCount;
        record->shortCount = amounts.brief[f];
        k = record->rotatedCount * sizeof(RotatedItem) + record->longCount * sizeof(LongEffect)
              + record->itemCount * sizeof(PackedItem) + record->shortCount * sizeof(ShortEffect);
        memcpy(record->items, &world.records[worldRecordBytes], k);
        worldRecordBytes += k;
    }
    EXPAND(amounts.sounds, sounds);
    for (f = 0; f < InputBatchSize; ++f) {
        audio = (WorldSound *)&world.records[worldRecordBytes];
        for (k = 0; k < amounts.sounds[f]; ++k) {
            soundFrames[eventWriteFrame + f].id[k] = audio[k].id;
            soundFrames[eventWriteFrame + f].x[k] = audio[k].x;
            soundFrames[eventWriteFrame + f].y[k] = audio[k].y;
            soundFrames[eventWriteFrame + f].z[k] = audio[k].z;
            worldRecordBytes += sizeof(WorldSound);
        }
        soundFrames[eventWriteFrame + f].count = amounts.sounds[f];
    }
    effectWriteFrame += InputBatchSize;
    if (effectWriteFrame >= PlaybackFrames)
        effectWriteFrame = 0;
    eventWriteFrame += InputBatchSize;
    if (eventWriteFrame >= PlaybackFrames)
        eventWriteFrame = 0;
    playbackPaused = 0;
    remotePlayback = 1;
    if (world.sequence < worldSequence) {
        recordingFrame = savedWriteFrames.player;
        enemyWriteFrame = savedWriteFrames.enemy;
        effectWriteFrame = savedWriteFrames.effects;
        eventWriteFrame = savedWriteFrames.events;
    } else {
        playerFramesReady += InputBatchSize;
        worldSequence += InputBatchSize;
    }
}
