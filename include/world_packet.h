#pragma once

#include "session_frames.h"

int attachmentChanged(int index);
int healthChanged(int index);
int poseChanged(int index);
int animationChanged(int index);

#include "session_packet.h"

struct WorldPose {
    short x, y, z, pitch, heading;
};
struct PoseBatch {
    WorldPose first, last;
};
struct AttachmentBatch {
    short model[InputBatchSize];
};
struct HealthBatch {
    struct { unsigned char current, previous; } value[InputBatchSize];
};
struct AnimationBatch {
    unsigned char source[InputBatchSize];
    struct {
        unsigned char animation;
        signed char blendFrames;
        unsigned char actorIndex, unknown;
    } change[InputBatchSize];
};

struct WorldView {
    float focalLength;
    float startEye[3], startTarget[3];
    float endEye[3], endTarget[3];
};

struct FrameCounts {
    unsigned short first : 4;
    unsigned short second : 4;
    unsigned short third : 4;
    unsigned short fourth : 4;
};

#pragma pack(push, 2)
struct WorldDisplay {
    signed char cursor, selection;
    unsigned char size;
    signed char items[6], extra;
    unsigned char counts[6];
    unsigned short alert;
    unsigned objective;
};
#pragma pack(pop)

struct WorldUpdate {
    unsigned sequence;
    WorldDisplay display[InputBatchSize];
    unsigned short attachments, health, poses, animations;
    FrameCounts gauges, sounds, rotated, items, full, brief;
    WorldView first, last;
    unsigned char records[1032];
};

struct WorldGauge {
    unsigned char actor, flags;
};

extern SessionPacket worldPacket;
extern int worldRecordBytes;

struct WorldSound {
    unsigned short id;
    short x, y, z;
};

void receivePlayerFrames(WorldUpdate world);
void receiveEnemyFrames(WorldUpdate world);
void receiveWorldEvents(WorldUpdate world);

struct EventCounts {
    union { int rotated[4], sounds[4]; };
    int full[4], items[4], brief[4];
};
