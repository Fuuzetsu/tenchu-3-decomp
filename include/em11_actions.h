#pragma once

#include "stage.h"

void em11Melee(Actor *actor);
void em11Volley(Actor *actor);
void em11SingleShot(Actor *actor);
void em11Strike(Actor *actor);
void fireEm11Shot(Actor *actor, int joint);
void updateEm11Shot(void *task);
