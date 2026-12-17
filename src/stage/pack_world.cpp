#include "world_packet.h"
#include "health_display.h"
#include "hud_frames.h"
#include "linkage.h"
#include "recorded_frame.h"
#include "scene_actor.h"

extern "C" void *memset(void *out, int value, unsigned size);

SessionPacket worldPacket(WorldFrames);
DATA_SECTION int worldRecordBytes = 0;

#define PACK_VIEW(out, in)                        \
    out.focalLength = in.focalLength;             \
    out.startEye[0] = in.startEye[0];             \
    out.startEye[1] = in.startEye[1];             \
    out.startEye[2] = in.startEye[2];             \
    out.startTarget[0] = in.startTarget[0];       \
    out.startTarget[1] = in.startTarget[1];       \
    out.startTarget[2] = in.startTarget[2];       \
    out.endEye[0] = in.endEye[0];                 \
    out.endEye[1] = in.endEye[1];                 \
    out.endEye[2] = in.endEye[2];                 \
    out.endTarget[0] = in.endTarget[0];           \
    out.endTarget[1] = in.endTarget[1];           \
    out.endTarget[2] = in.endTarget[2]

int packPlayerFrames()
{
    int frame;
    AttachmentBatch *items;
    AnimationBatch *changes;
    WorldUpdate *world = (WorldUpdate *)worldPacket.data();
    HealthBatch *values;
    int i, count;
    PoseBatch *moves;
    memset(world, 0, sizeof(*world));
    world->sequence = worldSequence;
    world->attachments = 0;
    world->health = 0;
    world->poses = 0;
    world->animations = 0;
#define BIT (1 << (i + PlaybackActors))
    for (i = 0; i < 2; ++i) {
        if (attachmentChanged(i))
            world->attachments |= BIT;
        if (healthChanged(i))
            world->health |= BIT;
        if (poseChanged(i))
            world->poses |= BIT;
        if (animationChanged(i))
            world->animations |= BIT;
    }
    worldRecordBytes = 0;
#define FRAMES playerFrames
#define ACTOR_COUNT 2
#define PLAYER_BANK
#include "pack_actors.inl"
#undef PLAYER_BANK
#undef ACTOR_COUNT
#undef FRAMES
#undef BIT

    PACK_VIEW(world->first, recordedViews[viewPlaybackFrame]);
    PACK_VIEW(world->last, recordedViews[viewPlaybackFrame + 3]);
    for (i = 0; i < InputBatchSize; ++i) {
#define BAG loadoutFrames[viewPlaybackFrame + i]
#define ALERT alertFrames[viewPlaybackFrame + i]
#define OBJECTIVE objectiveFrames[viewPlaybackFrame + i]
#define DISPLAY world->display[i]
        DISPLAY.cursor = BAG.cursor;
        DISPLAY.extra = BAG.extra;
        DISPLAY.items[0] = BAG.items[1];
        DISPLAY.items[1] = BAG.items[2];
        DISPLAY.items[2] = BAG.items[3];
        DISPLAY.items[3] = BAG.items[4];
        DISPLAY.items[4] = BAG.items[5];
        DISPLAY.items[5] = BAG.items[6];
        DISPLAY.size = BAG.size;
        DISPLAY.counts[0] = BAG.counts[1];
        DISPLAY.counts[1] = BAG.counts[2];
        DISPLAY.counts[2] = BAG.counts[3];
        DISPLAY.counts[3] = BAG.counts[4];
        DISPLAY.counts[4] = BAG.counts[5];
        DISPLAY.counts[5] = BAG.counts[6];
        if (BAG.selected < 0)
            DISPLAY.selection = 15;
        else
            DISPLAY.selection = BAG.selected;
        if (BAG.previous < 0)
            DISPLAY.selection |= 0xf0;
        else
            DISPLAY.selection |= BAG.previous << 4;
        if (ALERT.distance > 2000.0f)
            DISPLAY.alert = 2000;
        else
            DISPLAY.alert = (unsigned short)ALERT.distance;
        DISPLAY.alert |= (ALERT.alert & 15) << 12;
        DISPLAY.objective = OBJECTIVE.value & 0xffffff;
        DISPLAY.objective |= (OBJECTIVE.total & 7) << 24;
        if (jointPlayback) {
            if (jointLeader)
                DISPLAY.objective |= 0x40000000;
            DISPLAY.objective |= 0x80000000;
        }
#undef DISPLAY
#undef OBJECTIVE
#undef ALERT
#undef BAG
    }
    return 1;
}

int packEnemyFrames()
{
    int frame;
    AttachmentBatch *items;
    AnimationBatch *changes;
    WorldUpdate *world = (WorldUpdate *)worldPacket.data();
    HealthBatch *values;
    WorldGauge *displays;
    int i;
    SessionPoint *markers;
    int count;
    PoseBatch *moves;
#define BIT (1 << i)
    for (i = 0; i < stageActors.count; ++i) {
        if (attachmentChanged(i + 2))
            world->attachments |= BIT;
        if (healthChanged(i + 2))
            world->health |= BIT;
        if (poseChanged(i + 2))
            world->poses |= BIT;
        if (animationChanged(i + 2))
            world->animations |= BIT;
    }
#define FRAMES enemyFrames
#define ACTOR_COUNT stageActors.count
#include "pack_actors.inl"
#undef ACTOR_COUNT
#undef FRAMES
#undef BIT

    markers = (SessionPoint *)&world->records[worldRecordBytes];
    world->display[0].objective |= (sessionMarkers.count & 7) << 27;
    world->display[1].objective |= (sessionMarkers.count & 7) << 27;
    world->display[2].objective |= (sessionMarkers.count & 7) << 27;
    world->display[3].objective |= (sessionMarkers.count & 7) << 27;
    for (i = 0; i < sessionMarkers.count; ++i) {
        markers[i] = sessionMarkers.points[i];
        worldRecordBytes += sizeof(SessionPoint);
    }
    memset(&sessionMarkers, 0, sizeof(sessionMarkers));
    displays = (WorldGauge *)&world->records[worldRecordBytes];
    for (i = 0, count = 0; i < InputBatchSize; ++i) {
        for (frame = 0; frame < healthFrames[viewPlaybackFrame + i].count; ++frame) {
            displays[count].flags = healthFrames[viewPlaybackFrame + i].flags[frame];
            displays[count].actor = healthFrames[viewPlaybackFrame + i].actors[frame];
            ++count;
            worldRecordBytes += sizeof(WorldGauge);
        }
    }
    if (count % 2) {
        displays[count].flags = 0;
        displays[count].actor = 0xff;
        worldRecordBytes += sizeof(WorldGauge);
    }
    world->gauges.first = healthFrames[viewPlaybackFrame].count & 15;
    world->gauges.second = healthFrames[viewPlaybackFrame + 1].count & 15;
    world->gauges.third = healthFrames[viewPlaybackFrame + 2].count & 15;
    world->gauges.fourth = healthFrames[viewPlaybackFrame + 3].count & 15;
    return 1;
}
