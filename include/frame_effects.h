#pragma once

#include "actor_events.h"

struct FrameCut {
    float pitch, yaw, roll;
    short duration;
    unsigned short joint;
};

extern FrameCut frameCuts[6];
void stepJointEffect(Actor *actor, unsigned short joint);
void dustyJointEffect(Actor *actor, unsigned short joint);
void rippleJointEffect(Actor *actor, unsigned short joint);
void splashActorEffect(Actor *actor, unsigned short spread);
void presetCut(Actor *actor, unsigned short preset);
void directedCut(Actor *actor, unsigned short joint);
void globalPresetCut(Actor *actor, unsigned short preset);
void globalDirectedCut(Actor *actor, unsigned short joint);
int modelHasCutSound(int modelId);
