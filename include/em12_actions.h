#pragma once

#include "enemy_behavior.h"

int tryEm12PatrolInput(Actor *actor);
int tryEm12AlertInput(Actor *actor);
int tryEm12Alert(Actor *actor);
int tryEm12Patrol(Actor *actor);
void em12PatrolStance(Actor *actor);
void em12AlertStance(Actor *actor);
void em12TurnLeft(Actor *actor);
void em12TurnRight(Actor *actor);
void em12Walk(Actor *actor);
void em12Run(Actor *actor);

void stepEm12Leap(Actor *actor);
void em12Leap(Actor *actor);
void em12Type68Leap(Actor *actor);
void em12EatBait(Actor *actor);

void em12Grab(Actor *actor);
void em12Held(Actor *actor);
void em12GrabHit(Actor *actor);
void em12Type68Grab(Actor *actor);
void em12Type68Held(Actor *actor);
void em12Type68Hit(Actor *actor);
