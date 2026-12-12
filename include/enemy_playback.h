#pragma once

#include "actor_animation.h"

enum { PlaybackActors = 12, PlaybackFrames = 200 };

struct EnemyFrame {
    short x, y, z;
    short pitch, heading;
    short health, previousHealth, attachment;
    AnimationChange change;
};

extern EnemyFrame enemyFrames[PlaybackActors][PlaybackFrames];
extern int playbackFrame, recordingFrame, remotePlayback;

void recordEnemyFrames();
void playEnemyFrame(void *task, int index);
