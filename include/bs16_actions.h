#pragma once

#include "combo.h"

extern ActorFrameEvent *bs16Events[18], *bs17Events[18];

void bs16Combo(Actor *actor);
void bs16GuardRush(Actor *actor);
void bs16Quake(Actor *actor);
void createQuakePulse(Actor *actor);
void updateQuakePulse(void *data);
void createCurvingRocks(Actor *actor, float heading);
void updateCurvingRocks(void *data);
void bs16Grab(Actor *actor);
void bs16Held(Actor *actor);

void bs17Combo(Actor *actor);
void bs17Rush(Actor *actor);
void bs17Poison(Actor *actor);
void launchPoison(Actor *actor);
void updatePoisonPulse(void *data);
void bs17Capture(Actor *actor);
void bs17CaptureVictim(Actor *actor);
void damageShotSubject(Actor *actor, unsigned *value);
void bs17Grab(Actor *actor);
void bs17Held(Actor *actor);
