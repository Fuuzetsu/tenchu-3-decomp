#pragma once

#include "stage.h"

struct CharmShot : CollisionBody {
    Vec4 direction;
    Actor *owner;
    struct FlyingOfuda *effect;
    short stopped, triggered;
    float speed, distance;
    int unknownC4;
    short phase, timer;
};

enum CharmMode { CharmSpread, CharmDelayed, CharmDive };

void shootCharm(Actor *actor, int mode, float heading);
void launchCharm(Actor *actor, int mode, Vec4 *origin, Vec4 *direction);
void updateDelayedCharm(void *task);
void updateSpreadCharm(void *task);
void updateDivingCharm(void *task);

void readBs06Chain(Actor *actor);
void readBs06GuardChain(Actor *actor);
void bs06Combo(Actor *actor);
void bs06DelayedShot(Actor *actor);
void bs06Warp(Actor *actor);
void selectBs06Combo(Actor *actor);

struct CharmCircle : Task {
    Vec4 center, positions[6];
    struct FlyingOfuda *effects[6];
    float angles[6];
    Actor *owner;
    float radius, spin;
    float tilt[2], height[2];
    int action;
    short phase, timer;
};

struct CharmCounter : CollisionBody {
    Actor *owner;
    CharmCircle *circle;
    unsigned char unknownA8, registered;
    short phase, timer;
};

CharmCircle *createCharmCircle(Actor *actor);
CharmCounter *createCharmCounter(Actor *actor);
void bs06Counter(Actor *actor);
