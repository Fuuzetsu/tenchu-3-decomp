#pragma once

#include "stage.h"

void em09CaptureHit(Actor *actor);
void em09Capture(Actor *actor);
void em09Captured(Actor *actor);
void em09Cast(Actor *actor);
void em09Trail(Actor *actor);
void createEm09Cloud(Actor *actor);
void updateEm09Cloud(void *task);
