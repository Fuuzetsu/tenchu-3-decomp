#pragma once

#include "sphere_glow.h"

struct JointLight : Task {
    ModelLighting *model;
    short joint;
    Vec4 center;
    short cut;
    SphereGlow *glow;
};

struct HealingLights : Task {
    ModelLighting *model;
    Vec4 center[8];
    SphereGlow *glow[8];
    int color;
    unsigned char alpha;
    short phase, time;
};

JointLight *growJewel(ModelLighting *model, short joint);
JointLight *lightJewel(ModelLighting *model, short joint);
JointLight *flashBell(ModelLighting *model, short joint);
JointLight *growBell(ModelLighting *model, short joint);
JointLight *lightBell(ModelLighting *model, short joint);
HealingLights *createHealingLights(ModelLighting *model, short duration);
HealingLights *createWarmHealingLights(ModelLighting *model, short duration);
extern short healingJoints[8];

void triggerCutLight(Actor *actor, Vec4 *value, unsigned short joint, int type);
void startCutFade(ModelLighting *model, unsigned short fade, unsigned short step);
Task *createCutFuse(ModelLighting *model, short joint, const Vec4 *offset);
Task *createWandLight(ActorAttachment *item);
Task *createAyameSparks(ActorAttachment *item, ModelLighting *model, short joint);
Task *createIzaLight(ActorAttachment *item, short option);
