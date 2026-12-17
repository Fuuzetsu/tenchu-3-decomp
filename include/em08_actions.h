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
