#pragma once

#include "actor_events.h"

void stepPlayerCombo(Actor *actor);
void stepEnemyCombo(Actor *actor);
void stepCombo(Actor *actor);

extern ActorFrameEvent alternateDoubleHit[], alternateSingleHit[], upperStraightEvents[];
void alternateDoubleStrike(Actor *actor);
void alternateSingleStrike(Actor *actor);
void upperStraightCombo(Actor *actor);
void tesshuSlidingStrike(Actor *actor);
void tesshuAttack58(Actor *actor);
void tesshuAttack59(Actor *actor);
