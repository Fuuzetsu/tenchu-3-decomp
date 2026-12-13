#pragma once

#include "replay_effects.h"

enum SinmColor { SinmBlue, SinmViolet, SinmRed, SinmGold };

struct PowerAura : Task {
    ModelLighting *model;
    Vec4 joint[6], previous[6];
    union {
        struct { Vec4 position[6][4], velocity[6][4]; };
        unsigned char vectorStorage[48 * sizeof(Vec4)];
    };
    short tile[6][4];
    float size[6][4];
    union {
        struct { unsigned char alpha[6][4]; short remaining[6][4]; };
        unsigned char fades[72];
    };
    short phase[6][4];
    union {
        struct { short life, delay; };
        short *timer;
    };
    unsigned char intensity;
};

struct SinmEffect : Task {
    Vec4 center, lightPosition, position[4];
    float size[4];
    unsigned char alpha[4];
    short remaining[4], phase, color, stop;
    PowerAura *aura;
};

struct SinmMotes : Task {
    Vec4 position[6], velocity[6];
    unsigned char alpha[6];
    short life, phase, color;
};

extern int effectViewIndex, powerJoints[6];
Task *createVioletSinm(Vec4 *position);
Task *attachGoldSinm(Vec4 *position, ModelLighting *model, int duration, Task **linked);
void updateSinm(void *task);
void drawSinm(void *task);
void renderSinm(SinmEffect *effect, int screen);
void createSinmMotes(Vec4 *position, int color);
void updateSinmMotes(void *task);
void drawSinmMotes(void *task);
void renderSinmMotes(SinmMotes *effect);
PowerAura *createRedAura(ModelLighting *model, int duration);
PowerAura *createGoldAura(ModelLighting *model, int duration);
PowerAura *createTimedAura(ModelLighting *model, short *timer);
void updateRedAura(void *task);
void updateGoldAura(void *task);
void updateTimedAura(void *task);
void drawRedAura(void *task);
void drawGoldAura(void *task);
void drawTimedAura(void *task);
void renderRedAura(PowerAura *aura, int screen);
void renderGoldAura(PowerAura *aura, int screen);
