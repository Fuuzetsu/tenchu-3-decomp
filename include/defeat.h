#pragma once

#include "stage.h"

void stageDefeatAction(Actor *actor);
void removeDefeatedActor(Actor *actor);

void stealthDefeatAction(Actor *actor);
void stepDefeat(Actor *actor);
void lethalHitAction(Actor *actor);
extern ActorFrameEvent defeat47Events[], defeat48Events[], defeat49Events[], defeatType67Events[];
