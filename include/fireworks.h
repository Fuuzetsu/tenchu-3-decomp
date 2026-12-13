#pragma once

#include "block_pool.h"
#include "draw_packets.h"
#include "game_math.h"
#include "task.h"

struct Firework : Task {
    Vec4 position, startColor;
    union { Vec4 midColor, velocity; };
    union { Vec4 endColor, trailEnd; };
    Vec4 highlight;
    unsigned short phase, count;
    int unknown74;
    PoolAddress particles;
    float angle, size, alpha, scale, fade;
    int age, frameTime, duration;
    unsigned char unknown9C[0x2c];
    unsigned packetFlags;
    unsigned char unknownCC[0x2c];
    unsigned frameColor;
    unsigned char unknownFC[0x14];
};

Firework *createFirework(int count, const Vec4 *position, const Vec4 *start, const Vec4 *mid,
                         const Vec4 *end, float life, float speed, float size);
Firework *createFireworkTrail(const Vec4 *position, int duration);

struct FireworkSpark {
    Vec4 position, velocity;
    float progress, rate;
    unsigned short phase, unknown2A;
    union { int age, delay; };
};

struct FireworkPuff {
    Vec4 position;
    float angle, size, alpha, life;
    int phase, unknown24, delay, unknown2C;
};

extern TexturedPacket effectTileData[4];
void updateFirework(void *data);
void drawFirework(void *data);
int renderFirework(Firework *firework, int mode, TexturedPacket *tiles);
void updateFireworkTrail(void *data);
void drawFireworkTrail(void *data);
int renderFireworkTrail(Firework *trail, int mode, TexturedPacket *tiles);
void sparkPosition(Vec4 *out, const Vec4 *start, const Vec4 *velocity, float gravity, float drag, float time);
int drawSparkStreak(int type, const Vec4 *ends, const Vec4 *colors, int flags);

struct EffectFrameUV {
    unsigned short left, top, right, bottom;
};
extern EffectFrameUV gEffectFrames[9];
extern short gEffectDelays[9];

void updateGEffect(void *data);
void drawGEffect(void *data);
int renderGEffect(Firework *effect, int mode, TexturedPacket *tile);
