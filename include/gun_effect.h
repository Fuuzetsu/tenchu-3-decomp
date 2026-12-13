#pragma once

#include "replay_effects.h"

struct GunFlash : Task {
    Vec4 origin, position[10], velocity[10];
    float angle[10], spin[10], radius[10];
    short tile[10];
    unsigned char alpha[10];
    short life[10], timer, phase[10];
};

struct GunSmoke : Task {
    Vec4 origin, position[10], velocity[10];
    float radius[10];
    short tile[10];
    unsigned char alpha[10];
    short life[10], timer, phase[10];
};

struct GunFireTrail : Task {
    Vec4 origin, position[5], velocity[5];
    float radius[5];
    short tile[5];
    unsigned char alpha[5];
    short life[5], timer, phase[5];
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
