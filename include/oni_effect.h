#pragma once

#include "stage.h"

struct OniDrop : Task {
    ModelLighting *model;
    float *health;
    Vec4 position, previous, velocity;
    float height;
    short splashed, delay, phase;
};

struct OniBand : Task {
    ModelLighting *model;
    float *health;
    float period, time, radius, angle, spin, offset;
    short tile;
    float pulsePeriod, pulseTime, pulse;
    short tileTimer, phase;
};

struct OniFire : Task {
    ModelLighting *model;
    float *health;
    Vec4 base, axis, position[20], velocity[20];
    float angle[20], spin[20], radius[20];
    unsigned char alpha[20];
    short tile[20], life[20], phase[20], stop;
};

struct OniMirror : Task {
    ModelLighting *model;
    float *health;
    Vec4 base, axis, position[10], velocity[10];
    float radius[10];
    short life[10], phase[10], stop;
};

struct OniAura : Task {
    ModelLighting *model;
    Vec4 tip[2][8], inner[2][8];
    short enabled[2], subdivisions, phase;
    int slot;
};

void createOniEffects(ModelLighting *model, float *health);
int oniEffectVisible(ModelLighting *model, float health);
OniDrop *createOniDrop(ModelLighting *model, float *health);
void updateOniDrop(void *data);
void drawOniDrop(void *data);
void renderOniDrop(OniDrop *drop, int view);
void createOniBands(ModelLighting *model, float *health);
OniBand *createOniBand(ModelLighting *model, float *health, float offset);
void updateOniBand(void *data);
void drawOniBand(void *data);
void renderOniBand(OniBand *band);
OniFire *createOniFire(ModelLighting *model, float *health);
void updateOniFire(void *data);
void drawOniFire(void *data);
void renderOniFire(OniFire *fire, int view);
void updateOniMirror(void *data);
void drawOniMirror(void *data);
void renderOniMirror(OniMirror *mist, int view);

extern OniAura *oniAuras[2];
OniAura *createOniAura(ModelLighting *model);
void updateOniAura(void *data);
void drawOniAura(void *data);
void renderOniAura(OniAura *aura, int side);
