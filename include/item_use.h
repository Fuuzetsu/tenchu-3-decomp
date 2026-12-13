#pragma once

#include "actor_animation.h"
#include "actor_events.h"
#include "grapple.h"
#include "player_camera.h"
#include "view.h"

float headingFromOffset(float x, float z);
float headingTo(float targetX, float targetZ, float sourceX, float sourceZ);
int turnToAim(Actor *actor);
void turnAimNegative(Actor *actor);
void turnAimPositive(Actor *actor);
void retireHeldItem(Actor *actor);
void refundHeldItem(Actor *actor, int code);
void standByAction(Actor *actor);
int hasActorAction(Actor *actor, int action);
int tryQueuedAttack58(Actor *actor);
int tryQueuedAttack59(Actor *actor);
void useGrapple(Actor *actor);
void useIronSpike(Actor *actor);
void useRetrievingHook(Actor *actor);
extern ActorFrameEvent grappleEvents[], hookEvents[];

void pullToGrapple(Actor *actor);
void levelGrapplePitch(Actor *actor);
int dropFromGrapple(Actor *actor);
void startForwardOffset(Actor *actor, float distance, float step);
void applyForwardOffset(Actor *actor, Vec4 *point);
void advanceForwardOffset(Actor *actor);
void reverseForwardOffset(Actor *actor);
int probeActorGround(Actor *actor, float *height);
int reachFromGrapple(Actor *actor, float height);
int tryGrabLedge(Actor *actor, Vec4 *offset);
int correctActorCeiling(Actor *actor, const Vec4 *at, short movementOnly);
int clearActorCeiling(Actor *actor);
