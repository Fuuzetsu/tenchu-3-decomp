#pragma once

#include "stage.h"

// The large prefixes in these two pools are reserved by the Xbox
// task allocator. The particle updates and draws start after them.
struct WaterfallMist {
    unsigned char reserved[0x64020];
    Vec4 position[200];
    float radius[200];
    Vec4 velocity[200];
    float size[200];
    unsigned char alpha[200];
    short timer[200], phase[200];
};

struct WaterfallHaze {
    unsigned char reserved[0x12c020];
    Vec4 position[600];
    float radius[600];
    Vec4 velocity[600];
    float angle[600], spin[600], size[600];
    unsigned char alpha[600];
    short timer[600], phase[600];
};

struct WaterfallFoam {
    unsigned char reserved[0x20];
    Vec4 position[100], velocity[100];
    float size[100];
    unsigned char alpha[100];
    short timer[100], phase[100];
};

struct Waterfall : Task {
    Vec4 left, right, pool, velocity;
    float drop;
    short ending;
    WaterfallMist mist;
    WaterfallHaze haze;
    WaterfallFoam foam;
};

extern Task *stage26Waterfall;
Task *createStage26Waterfall();
void updateWaterfall(void *data);
void drawWaterfall(void *data);
void updateWaterfallMist(Waterfall *fall, WaterfallMist *mist);
void drawWaterfallMist(Waterfall *fall, WaterfallMist *mist);
void renderWaterfallMist(Waterfall *fall, WaterfallMist *mist, int screen);
void updateWaterfallHaze(Waterfall *fall, WaterfallHaze *haze);
void drawWaterfallHaze(Waterfall *fall, WaterfallHaze *haze);
void renderWaterfallHaze(Waterfall *fall, WaterfallHaze *haze, int screen);
void updateWaterfallFoam(Waterfall *fall, WaterfallFoam *foam);
void drawWaterfallFoam(Waterfall *fall, WaterfallFoam *foam);
void renderWaterfallFoam(Waterfall *fall, WaterfallFoam *foam);

struct FallRings;
struct FallRipples;
struct FallStream;
FallRings *createFallRings(const Vec4 *center);
FallRipples *createFallRipples(const Vec4 *center);
FallStream *createFallStream();

struct FallRings : Task {
    Vec4 center, position[3], corners[3][4];
    float size[3];
    unsigned char alpha[3];
    short timer[3], phase[3];
    unsigned areaMask;
};

struct FallRipples : Task {
    Vec4 center, position[3], corners[3][4];
    float size[3];
    short tile[3];
    unsigned char alpha[3];
    short phase[3], frame;
    unsigned areaMask;
};

unsigned stage4EffectMask(const Vec4 *position);
int effectMaskActive(unsigned mask);
FallRings *createPoolRings(const Vec4 *center);
void updatePoolRings(void *data);
void drawPoolRings(void *data);
void updateFallRings(void *data);
void drawFallRings(void *data);
void renderFallRings(FallRings *effect);
FallRipples *createPoolRipples(const Vec4 *center);
void updatePoolRipples(void *data);
void drawPoolRipples(void *data);
void renderPoolRipples(FallRipples *effect);
void updateFallRipples(void *data);
void drawFallRipples(void *data);
void renderFallRipples(FallRipples *effect);

struct StreamSpray {
    unsigned char reserved[0x64020];
    Vec4 position[200], velocity[200];
    float size[200];
    unsigned char alpha[200];
    short timer[200], phase[200];
};

struct FallStream : Task {
    Vec4 *path;
    float *width;
    short rows;
    float scroll[2], period, wave[2];
    short phase;
    StreamSpray spray;
};

extern Vec4 waterfallSource;
void updateFallStream(void *data);
void drawFallStream(void *data);
void renderFallStream(FallStream *fall, int layer);
void updateStreamSpray(FallStream *fall, StreamSpray *spray);
void drawStreamSpray(FallStream *fall, StreamSpray *spray);
void renderStreamSpray(FallStream *fall, StreamSpray *spray, int screen);

template<int Count>
struct PoolParticles : Task {
    Vec4 center, position[Count], velocity[Count];
    float size[Count];
    short tile[Count];
    unsigned char alpha[Count];
    short life[Count], phase[Count];
    unsigned areaMask;
};

typedef PoolParticles<15> PoolSpray;
typedef PoolParticles<10> PoolMist;

PoolSpray *createPoolSpray(const Vec4 *center);
void updatePoolSpray(void *data);
void drawPoolSpray(void *data);
void renderPoolSpray(PoolSpray *effect);
PoolMist *createPoolMist(const Vec4 *center);
void updatePoolMist(void *data);
void drawPoolMist(void *data);
void renderPoolMist(PoolMist *effect);

struct Cascade : Task {
    Vec4 center, flow;
    Vec4 position[15], velocity[15];
    float size[15], spread, drop;
    short delay[15], phase[15];
    unsigned areaMask;
};

struct CascadeStream : Task {
    Vec4 center, flow;
    short rows, unknown42;
    float spread;
    Vec4 *points;
    float scroll;
    short phase, unknown52;
    unsigned areaMask;
};

void startStage4Waterfalls();
void startStage6Waterfalls();
Cascade *createCascade(const Vec4 *source, const Vec4 *velocity, float spread, float height);
void updateCascade(void *data);
void drawCascade(void *data);
void renderCascade(Cascade *effect);
CascadeStream *createCascadeStream(const Vec4 *source, const Vec4 *velocity, float spread, float height);
void updateCascadeStream(void *data);
void drawCascadeStream(void *data);
void drawCascadeFace(CascadeStream *water, Vec4 *left, Vec4 *right, int index, int side);
