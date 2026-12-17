#pragma once

#include "actor_events.h"

void guardSelfHit(Actor *actor);
void guardItemDefeat(Actor *actor);
void guardBlastDefeat(Actor *actor);
void giveDefeatItem(Actor *actor);
void giveBlastItem(Actor *actor);
void giveTwinBlastItems(Actor *actor);
void retireBlastItems(Actor *actor);
void createGuardBlast(Actor *actor);
void createLargeGuardBlast(Actor *actor);
void updateGuardBlast(void *data);
