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
int correctActorCeiling(Actor *actor, const Vec4 *at, short movementOnly);
int clearActorCeiling(Actor *actor);
int useActorItem(Actor *actor);
int startItemAction(Actor *actor, int code);
void dispatchItemAction(Actor *actor);
void changeEquipmentAction(Actor *actor);

void useHealingPotion(Actor *actor);
void useAntidote(Actor *actor);
void useShuriken(Actor *actor);
void useNeedle(Actor *actor);
void useBlowpipe(Actor *actor);
void useCaltrop(Actor *actor);
void useGrenade(Actor *actor);
void useMine(Actor *actor);
void useSmokeBomb(Actor *actor);
void usePoisonedRice(Actor *actor);
void useColoredRice(Actor *actor);
void useStrengthPotion(Actor *actor);
void useKaryuScroll(Actor *actor);
void useCamouflageScroll(Actor *actor);
void useFireArrow(Actor *actor);
void useDisguise(Actor *actor);
void useRevival(Actor *actor);
void useSpreadShot(Actor *actor);
void useDogWhistle(Actor *actor);
void useMagazine(Actor *actor);
void useBambooGun(Actor *actor);
void usePinwheel(Actor *actor);
void useTrap(Actor *actor);
void useFireworks(Actor *actor);
void useCharm(Actor *actor);
void useEgg(Actor *actor);
void useRiceBall(Actor *actor);
void usePowderBox(Actor *actor);
void useScroll51(Actor *actor);
void useLongevityPotion(Actor *actor);
void useFlashBomb(Actor *actor);

extern ActorFrameEvent throwingEvents[], whistleEvents[];
void tossHandItem(Actor *actor);
void throwHandItem(Actor *actor);

extern ActorFrameEvent charmEvents[], ayamePrayerEvents[];
// The charm events start at the third prayer entry. Naming that address
// preserves the immediate address in both item handlers.
#ifdef _MSC_VER
extern ActorFrameEvent ayameCharmEvents[];
#else
#define ayameCharmEvents (ayamePrayerEvents + 2)
#endif
void restoreActorHealth(Actor *actor, float amount);
void eatFood(Actor *actor);

struct ProjectileAction {
    int readyAnimation, releaseAnimation, item;
    unsigned short readySound, releaseSound;
};

void resetAimView(Actor *actor);
void throwProjectile(Actor *actor);
void throwLowProjectile(Actor *actor);
void resumeLowStance(Actor *actor);
