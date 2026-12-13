#pragma once

#include "replay_effects.h"

struct McGunTrail {
    Vec4 position[10], previous[10], velocity[10];
    unsigned char alpha[10];
    short delay[10], phase[10];
};

struct McGun : Task {
    Vec4 origin, position, velocity;
    short timer;
    McGunTrail trail;
};

struct McSparks : Task {
    Vec4 start[10], end[10];
    unsigned char alpha[10];
    short phase, timer;
};

struct McFlash : Task {
    Vec4 position[4], velocity[4];
    short tile[4];
    float radius[4];
    unsigned char alpha[4];
    short phase, timer;
};

template <int Count>
struct McPuffs : Task {
    Vec4 position[Count], velocity[Count];
    short tile[Count];
    float radius[Count];
    short life[Count];
    unsigned char alpha[Count];
    short phase[Count], timer;
};

typedef McPuffs<6> McSmoke;
typedef McPuffs<8> McGas;

void updateMcGun(void *data);
void drawMcGun(void *data);
void updateMcGunTrail(McGun *effect, McGunTrail *trail);
void drawMcGunTrail(McGun *effect, McGunTrail *trail);
void renderMcGunTrail(McGun *effect, McGunTrail *trail);

McSparks *createMcSparks(const Vec4 *position, const Vec4 *direction);
McFlash *createMcFlash(const Vec4 *position, const Vec4 *direction);
McSmoke *createMcSmoke(const Vec4 *position, const Vec4 *direction);
McGas *createMcGas(const Vec4 *position, const Vec4 *direction);
void updateMcSparks(void *data);
void updateMcFlash(void *data);
void updateMcSmoke(void *data);
void updateMcGas(void *data);
void drawMcSparks(void *data);
void drawMcFlash(void *data);
void drawMcSmoke(void *data);
void drawMcGas(void *data);
void renderMcSparks(McSparks *sparks);
void renderMcFlash(McFlash *effect, int view);
void renderMcSmoke(McSmoke *effect, int view);
void renderMcGas(McGas *effect, int view);
