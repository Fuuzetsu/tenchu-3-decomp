#pragma once

#include "attack_selection.h"

void em08Slide(Actor *actor);
void em08Whirl(Actor *actor);
void em08Volley(Actor *actor);
void em08Throw(Actor *actor);
void em08Combo(Actor *actor);
void updateEm08Shot(void *task);
void fireEm08Shot(Actor *actor, int joint);
void em08Pickup(Actor *actor);
void selectEm08Attack(Actor *actor);
void em08Grab(Actor *actor);
void em08Held(Actor *actor);
void em08GrabHit(Actor *actor, int damage);
void em08Flight(Actor *actor);
void em08Idle(Actor *actor);
