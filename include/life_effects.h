#pragma once

#include "cut_actions.h"

struct LifeParticles {
    Vec4 position[40], velocity[40];
    float angle[40], spin[40];
    short tile[40];
    float size[40];
    unsigned char alpha[40];
    short timer[40], phase[40];
};

struct LifeSmoke {
    Vec4 position[20], velocity[20];
    float angle[20], spin[20];
    short tile[20];
    float size[20];
    unsigned char unknown398[60], alpha[20];
    short timer[20], phase[20];
};

struct LifeEffect : Task {
    short variant;
    Vec4 origin;
    short life, mode;
    LifeParticles sparks;
    LifeSmoke smoke;
};

enum LifeMode { LifeStarting, LifeSteady, LifeStopping };

void updateLifeEffect(void *task);
void drawLifeEffect(void *task);
void stepLifeParticles(LifeEffect *effect, LifeParticles *layer);
void drawLifeParticles(LifeEffect *effect, LifeParticles *layer);
void renderLifeParticles(LifeEffect *effect, LifeParticles *layer);
void stepLifeSmoke(LifeEffect *effect, LifeSmoke *layer);
void drawLifeSmoke(LifeEffect *effect, LifeSmoke *layer);
void renderLifeSmoke(LifeEffect *effect, LifeSmoke *layer);

void updateMysticEffect(void *task);
void drawMysticEffect(void *task);
void stepMysticParticles(LifeEffect *effect, LifeParticles *layer);
void drawMysticParticles(LifeEffect *effect, LifeParticles *layer);
void renderMysticParticles(LifeEffect *effect, LifeParticles *layer);
