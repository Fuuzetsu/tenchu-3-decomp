#pragma once

#include "attack_selection.h"

void readBs03Guard(Actor *actor);
void playFourAttackEvents(Actor *actor);
void bs03Attack59(Actor *actor);
void bs03Special(Actor *actor);
void bs03Attack57(Actor *actor);
void bs03Strike(Actor *actor);
void bs03Attack58(Actor *actor);
void bs03Grab(Actor *actor);
void bs03Held(Actor *actor);
void bs03Capture(Actor *actor);
void bs03CaptureVictim(Actor *actor);

extern ActorFrameEvent *bs03Events[18];
extern ActorFrameEvent bs03Attack58Events[], bs03CaptureEvents[];
