#pragma once

#include "attack_selection.h"

void bs04Charge(Actor *actor);
void bs04Whirl(Actor *actor);
void bs04Volley(Actor *actor);
void bs04Strike(Actor *actor);
void selectBs04Attack(Actor *actor);
void updateBs04Shot(void *task);
void fireBs04Shot(Actor *actor, int joint);
void bs04Grab(Actor *actor);
void bs04Held(Actor *actor);

extern ActorFrameEvent *bs04Events[18];
