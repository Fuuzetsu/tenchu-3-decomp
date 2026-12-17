#pragma once

#include "actor_events.h"

extern ActorFrameEvent enrageEvents[];
void tesshuAnimalCall(Actor *actor);
void enrageAction(Actor *actor);

extern ActorFrameEvent rikimaruControlEvents[], ayameControlEvents[];
void rikimaruMindControl(Actor *actor);
void ayameMindControl(Actor *actor);
