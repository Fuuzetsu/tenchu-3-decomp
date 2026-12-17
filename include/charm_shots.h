#pragma once

#include "attack_body.h"

struct CharmShot : AttackPulse {};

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
void chooseBs06Chain(Actor *actor);
void readBs06Guard(Actor *actor);
void bs06EnemyWarp(Actor *actor);
extern Vec4 bs06WarpPoints[][8];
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
