#pragma once

#include "attack_selection.h"

void bs13Special(Actor *actor);
void bs13Combo(Actor *actor);
void bs13Grab(Actor *actor);
void bs13Held(Actor *actor);

void readBs19Guard(Actor *actor);
void bs19Slide(Actor *actor);
void bs19Grab(Actor *actor);
void bs19Held(Actor *actor);
void bs19ArmCapture(Actor *actor);
void bs19ArmVictim(Actor *actor);

void bs19Hadou(Actor *actor);
void createHadouPulse(Actor *actor, float parameter);
void updateHadouPulse(void *data);
