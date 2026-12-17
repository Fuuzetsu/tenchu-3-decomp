#pragma once

#include "attack_selection.h"

void chooseBs02Chain(Actor *actor);
void readBs02Guard(Actor *actor);
void bs02GuardCombo(Actor *actor);
extern ActorFrameEvent *bs02Events[18];
extern ActorFrameEvent bs02Forward[], bs02Opening[], bs02SpecialEvents[], bs02Slide[];
extern ActorFrameEvent bs02Finish[], bs02Impact[];
