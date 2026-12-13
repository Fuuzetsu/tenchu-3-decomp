#pragma once

#include "knockdown.h"

void slowHitPair(Actor *target, CollisionBody *source);
void vibrateAttacker(CollisionBody *source);
void countFlameHit(Actor *actor, CollisionBody *source);
void startHitShot(Actor *actor, CollisionBody *source);
void updateAttackerEffect(Actor *actor, CollisionBody *source);
void playHitEffects(Actor *actor, CollisionBody *source, int joint);
void playHitAnimation(Actor *actor, CollisionBody *source, int animation, int voice, int joint, int blend);

int canUseUkemi(Actor *actor);
int canRollFromFall(Actor *actor);
int tryUkemi(Actor *actor);
int tryUkemiRoll(Actor *actor);
void ukemiAction(Actor *actor);
void ukemiRollAction(Actor *actor);

void beginStandingHit(Actor *actor);
void beginFallingHit(Actor *actor);
void playSimpleFlinch(Actor *actor);
void playFlinch(Actor *actor);
void flinchAction(Actor *actor);
void proneHitAction(Actor *actor);
