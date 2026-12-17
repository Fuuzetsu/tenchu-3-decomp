#pragma once

#include "stage.h"

void bs11Combo(Actor *actor);
void bs11DirectionalAttack(Actor *actor);
void bs11Attack58(Actor *actor);
void bs11BloodAttack(Actor *actor);
void createBloodPulse(Actor *actor);
void updateBloodPulse(void *data);

void bs11Throw(Actor *actor);
void bs11Thrown(Actor *actor);
void bs11Grab(Actor *actor);
void bs11Held(Actor *actor);
