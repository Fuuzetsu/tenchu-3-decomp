#pragma once

#include "item_actions.h"

void stepRetrievingHook(WorldItem *hook);
void hookDisplacement(WorldItem *hook, Vec4 *out, float *lateral, float *lift);
void drawOutgoingHook(void *data);
void redrawOutgoingHook(void *data);
void drawReturningHook(void *data);
void redrawReturningHook(void *data);
void returnHook(void *data);
void followRetrievingHook(void *data);
int tryHookPickup(WorldItem *hook);
