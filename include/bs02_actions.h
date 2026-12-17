#pragma once

#include "attack_selection.h"

void chooseBs02Chain(Actor *actor);
void readBs02Guard(Actor *actor);
void bs02GuardCombo(Actor *actor);
extern ActorFrameEvent *bs02Events[18];
extern ActorFrameEvent bs02Forward[], bs02Opening[], bs02SpecialEvents[], bs02Slide[];
extern ActorFrameEvent bs02Finish[], bs02Impact[];

void bs02Grab(Actor *actor);
void bs02Held(Actor *actor);
void bs02HeavyAttack(Actor *actor);
void bs02Throw(Actor *actor);
void bs02Thrown(Actor *actor);
void bs02DrainHit(Actor *actor, int points, int cut);
void bs02Capture(Actor *actor);
void bs02CaptureVictim(Actor *actor);
