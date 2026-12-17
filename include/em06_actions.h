#pragma once

#include "enemy_behavior.h"

int tryEm06Attack(Actor *actor);
int tryEm06PatrolMove(Actor *actor);
int tryEm06AlertMove(Actor *actor);
int tryEm06PatrolInput(Actor *actor);
int tryEm06AlertInput(Actor *actor);
int tryEm06Alert(Actor *actor);
int tryEm06Patrol(Actor *actor);
void em06PatrolStance(Actor *actor);
void em06AlertStance(Actor *actor);
void em06TurnLeft(Actor *actor);
void em06TurnRight(Actor *actor);
void em06Back(Actor *actor);
void em06Walk(Actor *actor);
void em06Run(Actor *actor);
void em06Attack(Actor *actor);
