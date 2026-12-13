#pragma once

#include "enemy_playback.h"

struct HealthEntry {
    unsigned short current, previous, maximum, actorIndex;
    int player;
    unsigned short flags, pulse, duration;
    unsigned char intensity, delay;
};

struct HealthList {
    unsigned count;
    HealthEntry entries[10];
};

struct HealthFrame {
    signed char count;
    unsigned char actors[4], flags[4];
};

extern HealthList pendingHealth, healthLists[2];
extern HealthFrame healthFrames[PlaybackFrames];
void recordHealthDisplay(int player, Actor *actor, int extended, unsigned flags);
void playHealthDisplays();
void shareHealthDisplays();
