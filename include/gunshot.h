#pragma once

#include "stage.h"

// The task requests only the body and direction. The remaining
// fields fit in the same rounded resource-pool block.
struct GunShotBody : CollisionBody {
    Vec4 direction;
};

struct GunShot : GunShotBody {
    Actor *owner;
    unsigned char unknownB4[8];
    float speed, distance;
    int unknownC4;
    short phase;
};

void createGunShot(Actor *actor, Vec4 *origin, Vec4 *direction, float speed);
void releaseGunShot(void *task);
void updateGunShot(void *task);
void shootHeldActor(Actor *actor);
void fireBlank(Actor *actor);
