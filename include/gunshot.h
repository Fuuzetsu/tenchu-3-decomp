#pragma once

#include "attack_body.h"

struct GunShot : AttackPulse {};

void createGunShot(Actor *actor, Vec4 *origin, Vec4 *direction, float speed);
void releaseGunShot(void *task);
void updateGunShot(void *task);
void shootHeldActor(Actor *actor);
void fireBlank(Actor *actor);
