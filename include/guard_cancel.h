#pragma once

#include "replay_effects.h"

struct GuardFlash {
    float angle, spin;
    unsigned char alpha;
    short phase;
};

struct GuardSparks {
    Vec4 point[40][2], velocity[40];
    unsigned char alpha[40];
    short life[40], unused, phase;
};

struct GuardWaves {
    Vec4 point[2][4], rotation[2];
    float radius[2];
    unsigned char alpha;
    short phase;
};

struct GuardCancel : Task {
    Vec4 center;
    short timer;
    GuardFlash flash;
    GuardSparks sparks;
    GuardWaves waves;
};

void updateGuardCancel(void *data);
void drawGuardCancel(void *data);
void updateGuardFlash(GuardCancel *effect, GuardFlash *flash);
void updateGuardSparks(GuardCancel *effect, GuardSparks *sparks);
void updateGuardWaves(GuardCancel *effect, GuardWaves *waves);
void drawGuardFlash(GuardCancel *effect, GuardFlash *flash);
void drawGuardSparks(GuardCancel *effect, GuardSparks *sparks);
void drawGuardWaves(GuardCancel *effect, GuardWaves *waves);
void renderGuardFlash(GuardCancel *effect, GuardFlash *flash, int view);
void renderGuardSparks(GuardCancel *effect, GuardSparks *sparks);
void renderGuardWaves(GuardCancel *effect, GuardWaves *waves);
