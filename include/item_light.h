#pragma once

#include "impact_particles.h"

struct ItemFlash : Task {
    Vec4 origin;
    float radius;
    unsigned char alpha;
    short timer, phase;
};

struct ItemSmoke : ImpactCloud<5> {};
struct ItemSparks : ImpactSparks {};

struct ItemFragments : Task {
    Vec4 origin, point[10][2], velocity[10];
    unsigned char alpha[10];
    short life[10], timer;
    // Drawing scans twenty flags. The last ten lie in cleared block padding.
    short phase[20];
};

void updateItemFlash(void *data);
void updateItemSmoke(void *data);
void updateItemSparks(void *data);
void updateItemFragments(void *data);
void drawItemFlash(void *data);
void drawItemSmoke(void *data);
void drawItemSparks(void *data);
void drawItemFragments(void *data);
void renderItemFlash(ItemFlash *flash, int view);
void renderItemSmoke(ItemSmoke *cloud, int view);
void renderItemSparks(ItemSparks *sparks);
void renderItemFragments(ItemFragments *fragments);
