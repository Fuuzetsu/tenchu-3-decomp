#pragma once

#include "actor_events.h"

void stepPlayerCombo(Actor *actor);
void stepEnemyCombo(Actor *actor);
void stepCombo(Actor *actor);

extern ActorFrameEvent alternateDoubleHit[], alternateSingleHit[], upperStraightEvents[];
void alternateDoubleStrike(Actor *actor);
void alternateSingleStrike(Actor *actor);
void upperStraightCombo(Actor *actor);
void tesshuSlidingStrike(Actor *actor);
void tesshuAttack58(Actor *actor);
void tesshuAttack59(Actor *actor);

enum ChainFollowup {
    ChainContinue = 1, ChainAction58, ChainAction19, ChainAction57
};

void stepPlayerChain(Actor *actor);
void stepEnemyChain(Actor *actor);
void stepGuardChain(Actor *actor);
void stepAttackChain(Actor *actor);

int tryChainMovement(Actor *actor);
int tryChainAction(Actor *actor);
int tryChainButtons(Actor *actor);
int tryQueuedChain(Actor *actor);
void readQueuedChain(Actor *actor);
void readChainButtons(Actor *actor);
void pollChainButtons(Actor *actor);
void pollChainAction(Actor *actor);
