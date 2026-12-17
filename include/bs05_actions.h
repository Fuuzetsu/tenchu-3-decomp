#pragma once

#include "attack_selection.h"

void bs05GuardCombo(Actor *actor);
void bs05Rush(Actor *actor);
void bs05AlternateAttack(Actor *actor);
void bs05CaptureHit(Actor *actor, unsigned *value);
void bs05Capture(Actor *actor);
void bs05CaptureVictim(Actor *actor);
extern ActorFrameEvent *bs05Events[18], *bs05AlternateEvents[18];
