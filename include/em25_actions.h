#pragma once

#include "enemy_behavior.h"

void em25Burst(Actor *actor);
void em25SingleShot(Actor *actor);
void em25Strike(Actor *actor);
void fireEm25Shot(Actor *actor, int joint);
void updateEm25Shot(void *task);
