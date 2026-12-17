#pragma once

#include "attack_selection.h"

void readBs01Followup(Actor *actor);
void chooseBs01Chain(Actor *actor);
void readBs01Guard(Actor *actor);
void bs01Rush(Actor *actor);

extern ActorFrameEvent *bs01Events[18];
void bs01CaptureHit(Actor *actor);
void bs01Capture(Actor *actor);
void bs01CaptureVictim(Actor *actor);
void bs01Throw(Actor *actor);
void bs01Thrown(Actor *actor);
void bs01Grab(Actor *actor);
void bs01Held(Actor *actor);
