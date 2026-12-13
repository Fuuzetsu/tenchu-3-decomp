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

struct AuraLayer {
    Vec4 position[8], velocity[8];
    short tile[8];
    float size[8];
    unsigned char alpha[8];
    short timer[8], phase[8];
};

struct AuraArcs {
    Vec4 points[3][8];
    unsigned char alpha[3][8];
    short life[3], delay[3], phase[3];
};

struct AuraBurst {
    Vec4 center, segment[8][2], velocity[8];
    unsigned char alpha[8];
    short life[8], timer, phase;
};

struct Aura : Task {
    ModelLighting *model;
    float *health;
    unsigned color;
    Vec4 position[14], previous[14];
    short life, fading;
    AuraLayer glow[14], mist[14];
    AuraArcs arcs;
    AuraBurst bursts[3];
};

Task *createAura(ModelLighting *model, float *health, unsigned color);
void updateAura(void *task);
void drawAura(void *task);
void stepAuraGlow(Aura *emitter, AuraLayer *effect, int joint);
void stepAuraMist(Aura *emitter, AuraLayer *effect, int joint);
void drawAuraGlow(Aura *emitter, AuraLayer *effect, int joint);
void drawAuraMist(Aura *emitter, AuraLayer *effect, int joint);
void renderAuraGlow(Aura *emitter, AuraLayer *effect, int joint, int screen);
void renderAuraMist(Aura *emitter, AuraLayer *effect, int joint, int screen);
void stepAuraArcs(Aura *emitter, AuraArcs *arcs);
void stepAuraBurst(Aura *emitter, AuraBurst *burst);
void drawAuraArcs(Aura *emitter, AuraArcs *arcs);
void drawAuraBurst(Aura *emitter, AuraBurst *burst);
void renderAuraArcs(Aura *emitter, AuraArcs *arcs);
void renderAuraNodes(Aura *emitter, AuraArcs *arcs, int screen);
void renderAuraBurst(Aura *emitter, AuraBurst *burst);
void createPurpleAura(ModelLighting *model, float *health);
void createGreenAura(ModelLighting *model, float *health);
void createBlueAura(ModelLighting *model, float *health);

struct SkullAura : Task {
    ModelLighting *model;
    float *health;
    Vec4 center[11], previous[11];
    Vec4 position[11][4], velocity[11][4];
    float size[11][4];
    unsigned char life[11][4];
    short ready, stop;
};

extern short skullJoints[11];
Task *createSkullAura(ModelLighting *model, float *health);
void updateSkullAura(void *task);
void sampleSkullJoint(SkullAura *aura, int joint);
void seedSkullParticle(SkullAura *aura, int i, int joint, int respawn);
void stepSkullParticle(SkullAura *aura, int i, int joint);
void drawSkullAura(void *task);
void renderSkullAura(SkullAura *aura, int viewIndex);

struct HeadOrigin : Task {
    ModelLighting *model;
    float *health;
    unsigned unknown28;
    Vec4 center, previous;
    short life, fading;
};

struct HeadLayers {
    AuraLayer glow, mist;
    struct SphereGlow *sphere;
};

// The retail reset loop clears fourteen shorts at each eight-slot phase
// array. The second write reaches into the pool's 256-byte rounding.
struct HeadEffect : HeadOrigin {
    union {
        HeadLayers layers;
        struct {
            unsigned char beforeGlow[sizeof(AuraLayer) - 8 * sizeof(short)];
            short glow[14];
            unsigned char between[sizeof(AuraLayer) - 14 * sizeof(short)];
            short mist[14];
        } reset;
    };
};

Task *createHeadEffect(ModelLighting *model, float *health);
void updateHeadEffect(void *task);
void drawHeadEffect(void *task);
void stepHeadGlow(HeadEffect *emitter, AuraLayer *effect);
void stepHeadMist(HeadEffect *emitter, AuraLayer *effect);
void drawHeadGlow(HeadEffect *emitter, AuraLayer *effect);
void drawHeadMist(HeadEffect *emitter, AuraLayer *effect);
void renderHeadGlow(HeadEffect *emitter, AuraLayer *effect, int screen);
void renderHeadMist(HeadEffect *emitter, AuraLayer *effect, int screen);
