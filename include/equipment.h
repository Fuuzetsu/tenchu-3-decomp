#pragma once

#include "stage.h"

void switchEquipmentSet(Actor *actor);
void swapEquipmentModel(Actor *actor);
void useBow(Actor *actor);
void useLowBow(Actor *actor);
void restoreBowEquipment(void *data);
void applyTimedEffect(Actor *actor, short duration, short delay, unsigned char flags, int state);
void drainEquipmentHealth(Actor *actor);
