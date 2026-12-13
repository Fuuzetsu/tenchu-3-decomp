#pragma once

#include "attached_body.h"
#include "wind.h"

struct WeaponPreset {
    int modelId, offset;
    float radius;
    unsigned flags;
    Vec4 start, end;
};

struct WeaponEffect : AttachedBody {
    unsigned flags;
    int active;
    float jointDistanceSquared;
    struct FireEffect *fire;
    Vec4 velocity, target;
};

struct WeaponMaster : Task {
    unsigned short closePhase, unknown22;
    int embeddingCount;
    unsigned char unknown28[8];
    WeaponEffect effects[32];
    Gust gusts[8];
};

extern WeaponMaster *weaponMaster;
extern WeaponPreset weaponPresets[36];

void initWeaponEffects();
void stopWeaponEffects();
void updateWeaponEffects(void *data);
void drawWeaponEffects(void *data);
void releaseWeaponEffects(void *data);
WeaponEffect *allocateWeaponEffect(int preset, unsigned short joint, ModelLighting *parent, Actor *owner);
void cancelWeaponEffect(void *data);
void initFlyingEffect(void *data);
void updateLooseEffect(void *data);

void drawFlyingModel(WeaponEffect *effect);
int findContactJoint(WeaponEffect *effect);
int traceFlyingModel(WeaponEffect *effect, int sound);
void updateFireArrow(void *data);
void burstFireArrow(void *data);
void updateArrow(void *data);
void updateEmbeddedArrow(void *data);
