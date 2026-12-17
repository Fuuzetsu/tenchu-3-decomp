#pragma once

#include "actor_events.h"

extern ActorFrameEvent *bs00Events[18];

enum Bs00Spell { IceShot, ThunderStrike, RockWave };

void bs00Warp(Actor *actor);
void bs00IceFan(Actor *actor);
void bs00Rocks(Actor *actor);
void bs00Thunder(Actor *actor);

void castBs00Spell(Actor *actor, int type, float heading);
void createThunderRing(Actor *actor);
void updateThunderStrike(void *data);
void updateIceShot(void *data);
void updateRockWave(void *data);
void updateRockStrike(void *data);
void updateThunderRing(void *data);

void bs00Grab(Actor *actor);
void bs00Held(Actor *actor);
