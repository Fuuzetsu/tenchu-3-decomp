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
