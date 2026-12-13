#pragma once

#include "stage.h"

extern short auraJoints[14];

struct AuraHeat {
    Vec4 position[8], velocity[8];
    float size[8];
    unsigned char unknown120[8];
    short timer[8], phase[8];
};

struct SecondAura : Task {
    ModelLighting *model;
    float *health;
    Vec4 position[14], previous[14];
    short life, fading;
    AuraHeat heat[14];
    short bleedDelay, smokeDelay;
};

struct AuraSmoke : Task {
    Vec4 *source;
    Vec4 center, position[8], velocity[8];
    short tile[8];
    float size[8];
    unsigned char alpha[8];
    short timer[8], phase[8], life, stop;
};

Task *createSecondAura(ModelLighting *model, float *health);
void updateSecondAura(void *task);
void drawSecondAura(void *task);
void stepAuraHeat(SecondAura *emitter, AuraHeat *effect, int joint);
void drawAuraHeat(SecondAura *emitter, AuraHeat *effect, int joint);
void renderAuraHeat(SecondAura *emitter, AuraHeat *effect, int joint);
Task *createAuraSmoke(Vec4 *source, short life);
void updateAuraSmoke(void *task);
void drawAuraSmoke(void *task);
void renderAuraSmoke(AuraSmoke *smoke);

struct AuraBreath : Task {
    ModelLighting *model;
    float *health;
    unsigned color;
    Vec4 center, position[8], velocity[8];
    float angle[8], spin[8];
    short tile[8];
    float size[8];
    unsigned char alpha[8];
    short timer[8], delay[8], phase[8], cycle, stop;
};

extern Vec4 auraBreathOffset;
Task *createAuraBreath(ModelLighting *model, float *health, unsigned color);
void updateAuraBreath(void *task);
void drawAuraBreath(void *task);
void renderAuraBreath(AuraBreath *smoke);
