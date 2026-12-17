#include "world_packet.h"
#include "health_display.h"

extern "C" void *memset(void *out, int value, unsigned size);

void receiveEnemyFrames(WorldUpdate world)
{
    int frame;
    AttachmentBatch *mappedItems;
    struct { float x, y, z; } travel;
    AnimationBatch *action;
    HealthBatch *life;
    WorldGauge *gauges;
    struct { float pitch, heading; } aimStep;
    int actor;
    SessionPoint *icons;
    int group;
    PoseBatch *pose;

    memset(&healthFrames[recordingFrame], 0, InputBatchSize * sizeof(HealthFrame));
#define BASE enemyWriteFrame
#define FRAMES enemyFrames
#define BIT (1 << actor)
#define ACTOR_COUNT stageActors.count
#include "receive_actors.inl"
#undef ACTOR_COUNT
#undef BIT
#undef FRAMES
#undef BASE

    memset(&sessionMarkers, 0, sizeof(sessionMarkers));
    sessionMarkers.count = (world.display[0].objective & 0x38000000) >> 27;
    icons = (SessionPoint *)&world.records[worldRecordBytes];
    for (actor = 0; actor < sessionMarkers.count; ++actor) {
        sessionMarkers.points[actor] = icons[actor];
        worldRecordBytes += sizeof(SessionPoint);
    }

    gauges = (WorldGauge *)&world.records[worldRecordBytes];
    healthFrames[enemyWriteFrame].count = world.gauges.first;
    healthFrames[enemyWriteFrame + 1].count = world.gauges.second;
    healthFrames[enemyWriteFrame + 2].count = world.gauges.third;
    healthFrames[enemyWriteFrame + 3].count = world.gauges.fourth;
    for (actor = 0, group = 0; actor < InputBatchSize; ++actor) {
        for (frame = 0; frame < healthFrames[enemyWriteFrame + actor].count; ++frame) {
            healthFrames[enemyWriteFrame + actor].flags[frame] = gauges[group].flags;
            healthFrames[enemyWriteFrame + actor].actors[frame] = gauges[group].actor;
            ++group;
            worldRecordBytes += sizeof(WorldGauge);
        }
    }
    if (gauges[group].actor == 0xff)
        worldRecordBytes += sizeof(WorldGauge);
    playbackPaused = 0;
    enemyWriteFrame += InputBatchSize;
    if (enemyWriteFrame >= PlaybackFrames)
        enemyWriteFrame = 0;
}
