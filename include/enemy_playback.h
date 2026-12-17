#pragma once

#include "actor_animation.h"

enum { PlaybackActors = 12, PlaybackFrames = 200 };

struct ActorFrame {
    short x, y, z;
    short pitch, heading;
    short health, previousHealth, attachment;
    AnimationChange change;
};

extern ActorFrame enemyFrames[PlaybackActors][PlaybackFrames];
extern int playbackFrame, recordingFrame, remotePlayback;

void recordEnemyFrames();
void playEnemyFrame(void *task, int index);

#pragma pack(push, 1)
struct PlayerAlertFrame {
    float distance;
    signed char alert;
};
#pragma pack(pop)
extern PlayerAlertFrame alertFrames[PlaybackFrames];
extern int viewPlaybackFrame;
