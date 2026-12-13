#pragma once

#include "stage.h"

int contactPriority(Actor *actor);
void yieldToContact(Actor *actor, CollisionBody *other);
void resistContact(Actor *actor, CollisionBody *other);
void resolveActorContacts(Actor *actor);
void resolvePlayerContacts(Actor *actor);
void startBladeClash(Actor *target, Actor *instigator);
int checkBladeClash(Actor *actor);
void updatePlayerLockOn(Actor *actor);
int turnToLockTarget(Actor *actor, float rate);

int grabCanBeReversed(Actor *actor);
int cannotGrab(Actor *target);
void beginGrabbedAction(Actor *target, Actor *attacker);
int grabStandingActor(Actor *actor, CollisionBody **bodies, int count);
int grabFallenActor(Actor *actor, Actor **bodies, int count, float *squared);
int tryGrabActor(Actor *actor);
int tryRunningGrab(Actor *actor, int force);
int tryDragBody(Actor *actor);
void oppositeMotionOffset(Actor *actor, int animation, float *x, float *z);
void setDamageGrace(Actor *actor, short frames);
void setActorTimer(Actor *actor, short frames);
void resetGrabGrace(Actor *actor, short frames);
