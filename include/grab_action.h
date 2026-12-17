#pragma once

#include "actor_contact.h"

int grabTargetReleased(Actor *actor, Actor *target);
int grabHolderReleased(Actor *actor, Actor *holder);
void setKnockdownTime(Actor *actor, int frames);
void damageHeldActor(Actor *actor, float damage);
void rikimaruGrabAction(Actor *actor);
void rikimaruHeldAction(Actor *actor);
void ayameGrabAction(Actor *actor);
void ayameHeldAction(Actor *actor);
void tesshuGrabAction(Actor *actor);
void tesshuHeldAction(Actor *actor);

void stepThrownActor(Actor *actor);
void startThrownContact(Actor *actor, float damage, unsigned flags, short impact);
void endThrownContact(Actor *actor);
void alignSharedMotion(Actor *actor, int animation);

void em05Grab(Actor *actor);
void em05Held(Actor *actor);
void em05GrabHit(Actor *actor);
void em05Slide(Actor *actor);
