#pragma once

#include "replay_effects.h"

struct GunFlash : Task {
    Vec4 origin, position[10], velocity[10];
    float angle[10], spin[10], radius[10];
    short tile[10];
    unsigned char alpha[10];
    short life[10], timer, phase[10];
};

template <int Count> struct GunCloud : Task {
    Vec4 origin, position[Count], velocity[Count];
    float radius[Count];
    short tile[Count];
    unsigned char alpha[Count];
    short life[Count], timer, phase[Count];
};

struct GunSmoke : GunCloud<10> {};
struct GunFireTrail : GunCloud<5> {};
struct GunHitFlash : GunCloud<10> {};
struct GunHitSmoke : GunCloud<5> {};

struct GunHitSparks : Task {
    Vec4 origin, point[20][4], velocity[20];
    unsigned char alpha[20];
    short life[20], timer, phase[20];
};

struct GunSmokeTrail : Task {
    Vec4 origin, position[20], direction[20], velocity[20];
    float radius[20];
    short tile[20];
    unsigned char alpha[20];
    short life[20], timer, phase[20];
};

struct GunSparks : Task {
    Vec4 origin, position[10], anchor[10], velocity[10];
    short timer, phase;
};

struct NakSpark : Task {
    ModelLighting *model;
    short frame;
};

extern short stopGunTrails;
void endGunTrails();
void updateNakSpark(void *data);
void createJointMcGunEffect(ModelLighting *model, int joint, const Vec4 *vector, int option);

void updateGunFlash(void *data);
void updateGunSmoke(void *data);
void updateGunFireTrail(void *data);
void updateGunSmokeTrail(void *data);
void updateGunSparks(void *data);
void drawGunFlash(void *data);
void drawGunSmoke(void *data);
void drawGunFireTrail(void *data);
void drawGunSmokeTrail(void *data);
void drawGunSparks(void *data);
void renderGunFlash(GunFlash *flash, int view);
void renderGunSmoke(GunSmoke *smoke, int view);
void renderGunFireTrail(GunFireTrail *trail, int view);
void renderGunSmokeTrail(GunSmokeTrail *trail, int view);
void renderGunSparks(GunSparks *sparks);

void updateGunHitFlash(void *data);
void updateGunHitSmoke(void *data);
void updateGunHitSparks(void *data);
void drawGunHitFlash(void *data);
void drawGunHitSmoke(void *data);
void drawGunHitSparks(void *data);
void renderGunHitFlash(GunHitFlash *cloud, int view);
void renderGunHitSmoke(GunHitSmoke *cloud, int view);
void renderGunHitSparks(GunHitSparks *sparks);
