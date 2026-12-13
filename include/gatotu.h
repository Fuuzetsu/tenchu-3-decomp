#pragma once

#include "attachment.h"

struct Gatotu : Task {
    Actor *owner;
    ModelLighting *model;
    EquipmentAttachment *item;
    short fullCharge, slot, phase, chargeTime, life;
};

struct GatotuSmoke {
    Vec4 position[32], velocity[32];
    float angle[32], spin[32], radius[32];
    unsigned char alpha[32];
    short tile[32], timer[32], phase[32], age;
};

struct GatotuGlow {
    float radius;
    unsigned char alpha;
    short phase;
};

struct GatotuSparks {
    Vec4 position[10];
    float radius[10], speed[10], angle[10], spin[10];
    Vec4 rotation[10];
    unsigned char alpha[10];
    short phase[10];
};

struct GatotuCharge : Task {
    Actor *owner;
    ModelLighting *model;
    EquipmentAttachment *item;
    Vec4 tip, base;
    short *release, life;
    GatotuSmoke smoke;
    GatotuGlow glow;
    GatotuSparks sparks;
};

struct GatotuFlash {
    Vec4 center;
    float radius;
    unsigned char alpha;
    short age, phase;
};

struct GatotuFan {
    Vec4 points[3];  // Tip and the two sides of the base.
    short phase;
};

struct GatotuBeam {
    Vec4 end, start, velocity;
    unsigned char alpha;
    short phase;
};

struct GatotuRelease : Task {
    Actor *owner;
    ModelLighting *model;
    EquipmentAttachment *item;
    short fullCharge;
    Vec4 tip, base;
    short life;
    GatotuFlash flash;
    GatotuFan fan;
    GatotuBeam beam;
};

extern Gatotu *gatotuSlots[2];
Gatotu *createGatotu(Actor *owner, int slot);
void updateGatotu(void *data);
void releaseGatotu(int slot);
void cancelGatotu(int slot);
GatotuCharge *createGatotuCharge(Gatotu *parent);
void updateGatotuCharge(void *data);
void drawGatotuCharge(void *data);
GatotuRelease *createGatotuRelease(Gatotu *parent);
void updateGatotuRelease(void *data);
void drawGatotuRelease(void *data);
void updateGatotuSmoke(GatotuCharge *effect, GatotuSmoke *smoke);
void drawGatotuSmoke(GatotuCharge *effect, GatotuSmoke *smoke);
void renderGatotuSmoke(GatotuCharge *effect, GatotuSmoke *smoke, int view);
void updateGatotuGlow(GatotuCharge *effect, GatotuGlow *glow);
void drawGatotuGlow(GatotuCharge *effect, GatotuGlow *glow);
void renderGatotuGlow(GatotuCharge *effect, GatotuGlow *glow, int view);
void updateGatotuSparks(GatotuCharge *effect, GatotuSparks *sparks);
void drawGatotuSparks(GatotuCharge *effect, GatotuSparks *sparks);
void renderGatotuSparks(GatotuCharge *effect, GatotuSparks *sparks, int view);
void updateGatotuFlash(GatotuRelease *effect, GatotuFlash *flash);
void drawGatotuFlash(GatotuRelease *effect, GatotuFlash *flash);
void renderGatotuFlash(GatotuRelease *effect, GatotuFlash *flash, int view);
void updateGatotuFan(GatotuRelease *effect, GatotuFan *fan);
void drawGatotuFan(GatotuRelease *effect, GatotuFan *fan);
void renderGatotuFan(GatotuRelease *effect, GatotuFan *fan);
void updateGatotuBeam(GatotuRelease *effect, GatotuBeam *beam);
void drawGatotuBeam(GatotuRelease *effect, GatotuBeam *beam);
void renderGatotuBeam(GatotuRelease *effect, GatotuBeam *beam);
