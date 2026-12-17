#pragma once

#include "stage.h"

enum ActorContactFlags {
    PlayerContact = 0x1000000, OtherActorContact = 0x2000000, HeadOnContact = 0x4000000
};

int contactPriority(Actor *actor);
void yieldToContact(Actor *actor, CollisionBody *other);
void resistContact(Actor *actor, CollisionBody *other);
void resolveActorContacts(Actor *actor);
void resolvePlayerContacts(Actor *actor);
void startBladeClash(Actor *target, Actor *instigator);
int checkBladeClash(Actor *actor);
void updatePlayerLockOn(Actor *actor);
int turnToLockTarget(Actor *actor, float rate);
int aimAtLockTarget(Actor *actor, float tolerance, float *heading, const Vec4 *origin);

int grabCanBeReversed(Actor *actor);
int cannotGrab(Actor *target);
void beginGrabbedAction(Actor *target, Actor *attacker);
int grabStandingActor(Actor *actor, CollisionBody **bodies, int count);
int grabFallenActor(Actor *actor, Actor **bodies, int count, float *squared);
int tryGrabActor(Actor *actor);
int tryRunningGrab(Actor *actor, int force);
int tryDragBody(Actor *actor, int unused);
void oppositeMotionOffset(Actor *actor, int animation, float *x, float *z);
void setDamageGrace(Actor *actor, short frames);
void setActorTimer(Actor *actor, short frames);
void resetGrabGrace(Actor *actor, short frames);

void dragBodyAction(Actor *actor);
int dragInterrupted(Actor *body, Actor *holder);
void draggedBodyAction(Actor *body);

struct ClashWatch : Task {
    Actor *owner;
};

void bladeClashAction(Actor *actor);
void leadBladeClash(Actor *actor);
void followBladeClash(Actor *actor);
void watchClash(void *data);
void stepClashFlash(Actor *actor);
