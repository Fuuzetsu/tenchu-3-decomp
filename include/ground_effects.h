#pragma once

#include "stage.h"

void createGroundDust(Vec4 *position);
void createGroundDust2(Vec4 *position);
Task *createHitSpark(Vec4 *position);
Task *createColoredDust(Vec4 *position, unsigned color);
void createSnowSpray(Actor *actor, Vec4 *position, int spread);
void createFineSnow(Actor *actor, Vec4 *position);
