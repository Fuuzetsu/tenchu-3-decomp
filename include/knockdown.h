#pragma once

#include "actor_contact.h"

void selectGetUpEvents(Actor *actor);
void recoverEnemyAlert(Actor *actor);
Actor *closerGetUpTarget(Actor *actor, Actor *target, float *limit);
Actor *findGetUpTarget(Actor *actor);
void faceGetUpTarget(Actor *actor, Actor *target, float step);
void approachEnemyHeading(Actor *actor, float limit);
