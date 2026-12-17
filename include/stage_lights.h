#pragma once

#include "lighting.h"
#include "collision.h"

struct FlameList {
    short count, capacity;
    Vec4 positions[32];
};

struct FlameContact : CollisionBody {
    Vec4 *positions;
    short index, count, phase;
};

extern FlameList candles, flames[2], flameContacts;
extern short flameLights[2][32];
extern Vec4 emptyFlame;

FlameContact *createFlameContact(Vec4 *positions, short count);
void updateFlameContact(void *task);
void setupCandles(short count, short flags);
void reserveFlameContacts(short capacity);
void startFlameContacts();
void clearFlameLights();
void setupFlames(unsigned short group, short count, signed char type, signed char contact, short flags);

struct CandleTask;
struct TorchTask;
struct LanternTask;
CandleTask *createCandles(Vec4 *positions, short *lights, short *count, short capacity, short flags);
TorchTask *createTorches(Vec4 *positions, short *lights, short *count, short capacity, short flags);
LanternTask *createLanterns(Vec4 *positions, short *lights, short *count, short capacity, short flags);

void placeCandles(const Vec4 *positions, int count);
void placeTorches(const Vec4 *positions, int count, int firstLight);

struct StageLights : Task {
    Vec4 *sites;
    float radius;
    unsigned char alpha[20];
    short frame;
};

extern short stageLightCounts[3];
extern Vec4 stageLightSites[36];
StageLights *startStageLights();
void updateStageLights(void *data);
void drawStageLight(StageLights *lights, int index, short first);
