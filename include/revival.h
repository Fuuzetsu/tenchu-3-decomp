#pragma once

#include "stage.h"

int tryRevival(Actor *actor);
int tryRevivalPoint(Actor *actor, float distance);
int searchRevivalRing(Actor *actor);
int searchNearAttacker(Actor *actor);
int actorDamageCategory(short category);
void resetActionState(Actor *actor);
void setAttachmentHighlight(ActorAttachment *item);

void requestMode12Action(Actor *actor);
void updateRevivingPlayer(void *data);
void redrawRevivingPlayer(void *data);
void updateStagePlayer(void *data);
void redrawStagePlayer(void *data);
