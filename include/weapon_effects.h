#pragma once

#include "collision.h"
#include "lighting.h"
#include "wind.h"

struct WeaponPreset {
    int modelId, offset;
    float radius;
    unsigned flags;
    Vec4 start, end;
};

struct WeaponEffect : CollisionBody {
    unsigned short phase, frame, preset, timer;
    ModelLighting model;
    struct Actor *owner;
    ModelLighting *parent;
    unsigned short unknown248, joint;
    unsigned flags;
    int active;
    unsigned unknown254;
    struct FireEffect *fire;
    Vec4 velocity, target;
};

struct WeaponMaster : Task {
    unsigned short closePhase, unknown22;
    int unknown24;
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
