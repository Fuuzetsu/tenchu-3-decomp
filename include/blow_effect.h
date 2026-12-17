#pragma once

#include "replay_effects.h"
#include "sphere_glow.h"

struct BlowChips {
    Vec4 position[20], velocity[20], rotation[20], spin[20];
    unsigned char alpha[20];
    short life[20], phase;
};

struct BlowStreaks {
    Vec4 points[10][4], velocity[10][4], rotation[10];
    short tile[10];
    unsigned char alpha[10];
    short timer[10], phase[10];
};

struct BlowEffect : Task {
    Vec4 origin, rotation;
    short timer;
    BlowChips chips;
    BlowStreaks streaks;
    FixedSphere *sphere;
    short glowTime;
};

void updateBlowEffect(void *data);
void drawBlowEffect(void *data);
void updateBlowChips(BlowEffect *hit, BlowChips *chips);
void updateBlowStreaks(BlowEffect *hit, BlowStreaks *streaks);
void drawBlowChips(BlowEffect *hit, BlowChips *chips);
void drawBlowStreaks(BlowEffect *hit, BlowStreaks *streaks);
void renderBlowChips(BlowEffect *hit, BlowChips *chips);
void renderBlowStreaks(BlowEffect *hit, BlowStreaks *streaks);
