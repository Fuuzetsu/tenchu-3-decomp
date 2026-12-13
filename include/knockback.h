#pragma once

#include "hit_action.h"

void beginKnockback(Actor *actor, ActorImpact *hit);
void knockbackAction(Actor *actor);
void heavyKnockback(Actor *actor);
void moveHeavyKnockback(Actor *actor);
void landHeavyKnockback(Actor *actor);
void risingHit(Actor *actor);
void moveRisingHit(Actor *actor);
void moveFirstHit(Actor *actor);
void moveRepeatHit(Actor *actor);
void landFrontHit(Actor *actor);
void landRepeatHit(Actor *actor);
void landRearHit(Actor *actor);

void wallImpactAction(Actor *actor);
void beginWallImpact(Actor *actor);
void moveToWallImpact(Actor *actor);
