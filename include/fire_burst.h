#pragma once

#include "replay_effects.h"

struct BurstFire : Task {
    Vec4 center, position[20], velocity[20];
    float angle[20], spin[20], size[20];
    short tile[20];
    unsigned char alpha[20];
    short remaining[20], life, phase[20];
};

struct BurstSmoke : Task {
    Vec4 center, position[30], velocity[30];
    float size[30];
    short tile[30];
    unsigned char alpha[30];
    short remaining[30], life, phase[30];
};

struct BurstSparks : Task {
    struct Segment { Vec4 head, tail; } segment[30];
    Vec4 velocity[30];
    unsigned char alpha[30];
    short life, phase;
};

void updateBurstFire(void *task);
void drawBurstFire(void *task);
void renderBurstFire(BurstFire *fire, int screen);
void updateBurstPlume(void *task);
void drawBurstPlume(void *task);
void renderBurstPlume(BurstFire *fire, int screen);
void updateBurstSmoke(void *task);
void drawBurstSmoke(void *task);
void renderBurstSmoke(BurstSmoke *smoke, int screen);
void updateBurstSparks(void *task);
void drawBurstSparks(void *task);
void renderBurstSparks(BurstSparks *sparks, int screen);
