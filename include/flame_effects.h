#pragma once

#include "stage_lights.h"
#include "task.h"

struct FlameTask : Task {
    Vec4 *positions;
    short *lightIds, *count;
    short capacity, flags;
};

struct FireParticles {
    Vec4 position[8], velocity[8];
    float angle[8], spin[8];
    short frame[8];
    float size[8];
    unsigned char alpha[8];
    short life[8], phase[8];
};

struct TorchParticles : FireParticles {
    float unknown198;
};

struct SmokeParticles {
    Vec4 position[8], velocity[8];
    short frame[8];
    float size[8];
    unsigned char alpha[8];
    short life[8], phase[8];
};

struct CandleCore {
    Vec4 position;
    short frame;
    float size;
    short delay, phase;
};

struct TorchCore {
    Vec4 position[8], velocity[8];
    float size[8];
    unsigned char alpha[8];
    short life[8], phase[8];
};

struct FlameGlow {
    float radius;
    unsigned char alpha;
    short intensity, phase;
};

struct LanternParticles {
    Vec4 position[16];
    float radius[16], angle[16], speed[16], height[16];
    short frame[16];
    float size[16];
    unsigned char alpha[16];
    short life[16], phase[16];
};

struct CandleTask : FlameTask {
    FireParticles *fire;
    CandleCore *core;
    FlameGlow *glow;
    SmokeParticles *smoke;
};

struct TorchTask : FlameTask {
    TorchParticles *fire;
    TorchCore *core;
    FlameGlow *glow;
    SmokeParticles *smoke;
};

struct LanternTask : FlameTask {
    FlameGlow *glow;
    LanternParticles *particles;
};

void updateCandles(void *task);
void drawCandles(void *task);
void updateTorches(void *task);
void drawTorches(void *task);
void updateLanterns(void *task);
void drawLanterns(void *task);

#define FLAME_LAYER(name, owner, layer) \
    void update##name(owner *task, layer *effect, int index); \
    void draw##name(owner *task, layer *effect, int index)
FLAME_LAYER(CandleFire, CandleTask, FireParticles);
FLAME_LAYER(CandleCore, CandleTask, CandleCore);
FLAME_LAYER(CandleGlow, CandleTask, FlameGlow);
FLAME_LAYER(CandleSmoke, CandleTask, SmokeParticles);
FLAME_LAYER(TorchFire, TorchTask, TorchParticles);
FLAME_LAYER(TorchCore, TorchTask, TorchCore);
FLAME_LAYER(TorchGlow, TorchTask, FlameGlow);
FLAME_LAYER(TorchSmoke, TorchTask, SmokeParticles);
FLAME_LAYER(LanternGlow, LanternTask, FlameGlow);
FLAME_LAYER(LanternParticles, LanternTask, LanternParticles);
#undef FLAME_LAYER

void renderCandleFire(CandleTask *task, FireParticles *effect, int view);
void renderCandleCore(CandleTask *task, CandleCore *effect, int view);
void renderCandleGlow(CandleTask *task, FlameGlow *effect, int index, int view);
void renderCandleSmoke(CandleTask *task, SmokeParticles *effect, int view);
void renderTorchFire(TorchTask *task, TorchParticles *effect, int view);
void renderTorchCore(TorchTask *task, TorchCore *effect, int view);
void renderTorchGlow(TorchTask *task, FlameGlow *effect, int index, int view);
void renderTorchSmoke(TorchTask *task, SmokeParticles *effect, int view);
void renderLanternGlow(LanternTask *task, FlameGlow *effect, int index, int view);
void renderLanternParticles(LanternTask *task, LanternParticles *effect, int view);

struct Campfire : Task {
    Vec4 center, position[64], velocity[64];
    float angle[64], spin[64];
    short tile[64];
    float size[64];
    unsigned char alpha[64];
    short life[64], phase[64];
};

void createStage6Fire();
Campfire *createCampfire(const Vec4 *position);
void updateCampfire(void *data);
void drawCampfire(void *data);
void renderCampfire(Campfire *fire);
