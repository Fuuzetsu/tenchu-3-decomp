#include "world_packet.h"
#include "health_display.h"
#include "hud_frames.h"
#include "recorded_frame.h"
#include "scene_actor.h"
#include "sound_frame.h"

extern unsigned char hideOverlay;
extern "C" void *memset(void *out, int value, unsigned size);
extern "C" void *memcpy(void *out, const void *in, unsigned size);

struct ViewStep {
    float x, y, z;
};

struct TargetStep {
    // The actor interpolation also uses the first two components.
    union { float x, pitch; };
    union { float y, heading; };
    float z;
};

struct MissingFrames {
    int destination, anchor, missing, group;
    PoseBatch *incoming;
    int age;
};

#define ADVANCE_GROUP(cursor)                   \
    cursor += InputBatchSize;                   \
    if (cursor >= PlaybackFrames)                \
        cursor = 0

#define STEP_VECTOR(out, first, last, steps)                         \
    out.x = (last[0] - first[0]) / steps;                            \
    out.y = (last[1] - first[1]) / steps;                            \
    out.z = (last[2] - first[2]) / steps

#define STEP_VIEW(first, last, steps)                                \
    lensStep = (last.focalLength - first.focalLength) / steps;        \
    STEP_VECTOR(startEye, first.startEye, last.startEye, steps);      \
    STEP_VECTOR(aimStep, first.startTarget, last.startTarget, steps);  \
    STEP_VECTOR(endEye, first.endEye, last.endEye, steps);            \
    STEP_VECTOR(lookEnd, first.endTarget, last.endTarget, steps)

#define APPLY_VECTOR(out, from, step, t)            \
    out[0] = from[0] + t * step.x;                  \
    out[1] = from[1] + t * step.y;                  \
    out[2] = from[2] + t * step.z

#define APPLY_VIEW(out, from, t)                                      \
    out.focalLength = from.focalLength + t * lensStep;                 \
    APPLY_VECTOR(out.startEye, from.startEye, startEye, t);            \
    APPLY_VECTOR(out.startTarget, from.startTarget, aimStep, t);       \
    APPLY_VECTOR(out.endEye, from.endEye, endEye, t);                  \
    APPLY_VECTOR(out.endTarget, from.endTarget, lookEnd, t)

void receivePlayerFrames(WorldUpdate world)
{
    MissingFrames delay;
    int frame, sub;
    AttachmentBatch *mappedItems;
    ViewStep startEye, endEye;
    AnimationBatch *action;
    HealthBatch *life;
    TargetStep aimStep;
    ViewStep lookEnd;
    int actor, group;
    float lensStep;
    PoseBatch *pose;

    if (world.sequence < worldSequence) {
        delay.age = worldSequence - world.sequence;
        delay.age = (PlaybackFrames - delay.age + recordingFrame) % PlaybackFrames;
        savedWriteFrames.player = recordingFrame;
        savedWriteFrames.enemy = enemyWriteFrame;
        savedWriteFrames.effects = effectWriteFrame;
        savedWriteFrames.events = eventWriteFrame;
        recordingFrame = delay.age;
        enemyWriteFrame = delay.age;
        effectWriteFrame = delay.age;
        eventWriteFrame = delay.age;
    } else if (world.sequence > worldSequence) {
        delay.missing = world.sequence - worldSequence;
        delay.group = delay.missing / InputBatchSize;
        delay.anchor = (recordingFrame + PlaybackFrames - InputBatchSize) % PlaybackFrames;
        playbackPaused = 0;
        remotePlayback = 1;
        for (actor = 0; actor < delay.group; ++actor) {
            memcpy(&playerFrames[0][recordingFrame], &playerFrames[0][delay.anchor],
                   InputBatchSize * sizeof(ActorFrame));
            memcpy(&playerFrames[1][recordingFrame], &playerFrames[1][delay.anchor],
                   InputBatchSize * sizeof(ActorFrame));
            for (frame = 0; frame < InputBatchSize; ++frame) {
                playerFrames[0][recordingFrame + frame].change.source = 4;
                playerFrames[0][recordingFrame + frame].change.animation = 0xff;
                playerFrames[1][recordingFrame + frame].change.source = 4;
                playerFrames[1][recordingFrame + frame].change.animation = 0xff;
            }
            memset(&recordedViews[recordingFrame], 0, InputBatchSize * sizeof(RecordedView));
            memcpy(&loadoutFrames[recordingFrame], &loadoutFrames[delay.anchor],
                   InputBatchSize * sizeof(LoadoutFrame));
            memcpy(&alertFrames[recordingFrame], &alertFrames[delay.anchor],
                   InputBatchSize * sizeof(PlayerAlertFrame));
            memcpy(&objectiveFrames[recordingFrame], &objectiveFrames[delay.anchor],
                   InputBatchSize * sizeof(ObjectiveFrame));
            for (frame = 0; frame < stageActors.count; ++frame) {
                memcpy(&enemyFrames[frame][enemyWriteFrame], &enemyFrames[frame][delay.anchor],
                       InputBatchSize * sizeof(ActorFrame));
                for (sub = 0; sub < InputBatchSize; ++sub) {
                    enemyFrames[frame][enemyWriteFrame + sub].change.source = 4;
                    enemyFrames[frame][enemyWriteFrame + sub].change.animation = 0xff;
                }
            }
            memset(&healthFrames[recordingFrame], 0, InputBatchSize * sizeof(HealthFrame));
            memcpy(&effectFrames[eventWriteFrame], &effectFrames[delay.anchor],
                   InputBatchSize * sizeof(RecordedFrame));
            for (frame = 0; frame < InputBatchSize; ++frame) {
                effectFrames[eventWriteFrame + frame].longCount = 0;
                effectFrames[eventWriteFrame + frame].shortCount = 0;
            }
            memset(&soundFrames[eventWriteFrame], 0, InputBatchSize * sizeof(SoundFrame));
            playerFramesReady += InputBatchSize;
            ADVANCE_GROUP(recordingFrame);
            ADVANCE_GROUP(enemyWriteFrame);
            ADVANCE_GROUP(effectWriteFrame);
            ADVANCE_GROUP(eventWriteFrame);
        }
        delay.anchor = (delay.anchor + InputBatchSize - 1) % PlaybackFrames;
        worldRecordBytes = 0;
#define PLAYER_BANK
#define BIT (1 << (actor + PlaybackActors))
#define FRAMES playerFrames
#define ACTOR_COUNT 2
#include "bridge_poses.inl"
        for (actor = 0; actor < 2; ++actor) {
            if (world.animations & BIT)
                worldRecordBytes += sizeof(AnimationBatch);
        }
#undef ACTOR_COUNT
#undef FRAMES
#undef BIT
#undef PLAYER_BANK

        STEP_VIEW(recordedViews[delay.anchor], world.first, (delay.missing + 2));
        for (actor = 0; actor < delay.missing; ++actor) {
            delay.destination = (delay.anchor + actor + 1) % PlaybackFrames;
            APPLY_VIEW(recordedViews[delay.destination], recordedViews[delay.anchor], (actor + 1));
        }
#define BIT (1 << actor)
#define FRAMES enemyFrames
#define ACTOR_COUNT stageActors.count
#include "bridge_poses.inl"
#undef ACTOR_COUNT
#undef FRAMES
#undef BIT
        worldSequence = world.sequence;
    }

    worldRecordBytes = 0;
#define BASE recordingFrame
#define FRAMES playerFrames
#define BIT (1 << (actor + PlaybackActors))
#define ACTOR_COUNT 2
#define PLAYER_BANK
#define travel startEye
#include "receive_actors.inl"
#undef travel
#undef PLAYER_BANK
#undef ACTOR_COUNT
#undef BIT
#undef FRAMES
#undef BASE

    STEP_VIEW(world.first, world.last, 3.0f);
    for (actor = 0; actor < InputBatchSize; ++actor) {
        APPLY_VIEW(recordedViews[recordingFrame + actor], world.first, actor);
    }
    for (actor = 0; actor < InputBatchSize; ++actor) {
#define BAG loadoutFrames[recordingFrame + actor]
#define ALERT alertFrames[recordingFrame + actor]
#define OBJECTIVE objectiveFrames[recordingFrame + actor]
#define DISPLAY world.display[actor]
        BAG.cursor = DISPLAY.cursor;
        BAG.extra = DISPLAY.extra;
        BAG.items[0] = 0;
        BAG.items[1] = DISPLAY.items[0];
        BAG.items[2] = DISPLAY.items[1];
        BAG.items[3] = DISPLAY.items[2];
        BAG.items[4] = DISPLAY.items[3];
        BAG.items[5] = DISPLAY.items[4];
        BAG.items[6] = DISPLAY.items[5];
        BAG.size = DISPLAY.size;
        BAG.counts[0] = 1;
        BAG.counts[1] = DISPLAY.counts[0];
        BAG.counts[2] = DISPLAY.counts[1];
        BAG.counts[3] = DISPLAY.counts[2];
        BAG.counts[4] = DISPLAY.counts[3];
        BAG.counts[5] = DISPLAY.counts[4];
        BAG.counts[6] = DISPLAY.counts[5];
        if ((DISPLAY.selection & 15) == 15)
            BAG.selected = -1;
        else
            BAG.selected = DISPLAY.selection & 15;
        if ((DISPLAY.selection & 0xf0) == 0xf0)
            BAG.previous = -1;
        else
            BAG.previous = (DISPLAY.selection & 0xf0) >> 4;
        ALERT.distance = (float)(DISPLAY.alert & 0xfff);
        ALERT.alert = (DISPLAY.alert & 0xf000) >> 12;
        OBJECTIVE.value = DISPLAY.objective & 0xffffff;
        OBJECTIVE.total = (DISPLAY.objective & 0x7000000) >> 24;
        if (DISPLAY.objective & 0x80000000) {
            if (DISPLAY.objective & 0x40000000)
                jointLeader = 1;
            else
                jointLeader = 0;
            jointPlayback = 1;
            hideOverlay = 1;
        } else {
            jointPlayback = 0;
            hideOverlay = 0;
        }
#undef DISPLAY
#undef OBJECTIVE
#undef ALERT
#undef BAG
    }
    ADVANCE_GROUP(recordingFrame);
}
