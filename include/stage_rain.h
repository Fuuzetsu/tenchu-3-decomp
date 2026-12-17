#pragma once

#include "game_math.h"
#include "task.h"

enum RainEndpoint { RainHead, RainTail };

struct RainStreaks {
    Vec4 lines[32][2];
    float speed[32];
    short state[32];
};

struct RainMist {
    Vec4 position[16];
    float speed[16], size[16];
    short state[16];
};

struct RainLeaves {
    Vec4 position[5], rotation[5], spin[5];
    unsigned char alpha[5];
    short state;
};

template <int Count>
struct RainSplashes {
    Vec4 position[Count];
    float size[Count];
    unsigned char alpha[Count];
};

typedef RainSplashes<16> RainRings;
typedef RainSplashes<24> RainSpray;

struct StageRain : Task {
    Vec4 center;
    RainStreaks streaks;
    RainMist mist;
    RainLeaves leaves;
    RainRings rings;
    RainSpray spray;
};

extern signed char stopStageRain;

StageRain *startStageRain();
void endStageRain();
void updateStageRain(void *task);
void drawStageRain(void *task);

void updateRainStreaks(StageRain *rain, RainStreaks *streaks);
void updateRainMist(StageRain *rain, RainMist *mist);
void updateRainLeaves(StageRain *rain, RainLeaves *leaves);
void updateRainRings(StageRain *rain, RainRings *rings);
void updateRainSpray(StageRain *rain, RainSpray *spray);

void drawRainStreaks(StageRain *rain, RainStreaks *streaks);
void drawRainMist(StageRain *rain, RainMist *mist);
void drawRainLeaves(StageRain *rain, RainLeaves *leaves);
void drawRainRings(StageRain *rain, RainRings *rings, int frame);
void drawRainSpray(StageRain *rain, RainSpray *spray, int frame);

int weatherRegion(int stage, const Vec4 *point);
void limitRainCount(int *count, const Vec4 *point);

struct StageMist : Task {
    Vec4 center, position[48], velocity[48];
    short tile[48];
    float radius[48];
    unsigned char alpha[48];
    short life[48], phase[48];
};

StageMist *createStageMist();
void updateStageMist(void *data);
void drawStageMist(void *data);
void renderStageMist(StageMist *mist);
