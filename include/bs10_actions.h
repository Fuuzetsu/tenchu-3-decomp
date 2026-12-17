#pragma once

#include "attack_selection.h"

struct Bs10BowChange : Task {
    Actor *actor;
    int action;
};

extern ActorFrameEvent bs10SlideEvents[];
void bs10Gatotu(Actor *actor);
void bs10Bow(Actor *actor);
void restoreBs10Bow(void *data);
void selectBs10Attack(Actor *actor);
