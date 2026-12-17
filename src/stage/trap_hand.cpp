#include "trap_hands.h"
#include "body_list.h"

void registerHand(TrapHand *hand)
{
    if (!(hand->flags & HandRegistered)) {
        registerActor(hand);
        hand->flags |= HandRegistered;
        assignActorSerial(hand);
    }
}

void unregisterHand(TrapHand *hand)
{
    if (hand->flags & HandRegistered) {
        unregisterActor(hand);
        hand->flags &= ~HandRegistered;
    }
}

void animateHand(TrapHand *hand)
{
    if (hand->flags & HandActive) {
        if (advanceModelAnimation(&hand->lighting))
            hand->flags |= HandMotionEnded;
        if (hand->lighting.flags & 0x20000)
            drawActorModel(&hand->lighting, 0x3002);
        else
            drawActorModel(&hand->lighting, 2);
    }
}

void withdrawHand(void *data)
{
    TrapHand *hand = (TrapHand *)data;
    switch (hand->phase) {
    case 0:
        hand->flags &= ~HandMotionEnded;
        initModelAnimation(&hand->lighting, 63, 4);
        hand->reachTime = 10;
        ++hand->phase;
    case 1:
        if (hand->flags & HandMotionEnded) {
            hand->flags &= ~HandActive;
            hand->update = emptyTask;
            hand->phase = 0;
            return;
        }
    }
    animateHand(hand);
}

void releaseGrip(void *data)
{
    TrapHand *arm = (TrapHand *)data;
    Actor *player = playerActors[0];
    switch (arm->phase) {
    case 0:
        arm->lighting.motionFlags |= 1;
        initModelAnimation(&arm->lighting, 63, 6);
        arm->flags &= ~HandMotionEnded;
        ++arm->phase;
    case 1:
        if (arm->flags & HandMotionEnded) {
            arm->flags &= ~HandMotionEnded;
            arm->flags &= ~HandActive;
            arm->lighting.motionFlags &= ~1;
            arm->update = emptyTask;
            arm->phase = 0;
            return;
        }
    }
    animateHand(arm);
}

void loadHand(void *data)
{
    TrapHand *hand = (TrapHand *)data;
    switch (hand->phase) {
    case 0:
        if (!loadActorModel(&hand->lighting, 63, 0))
            return;
        hand->lighting.viewDetail[1] = 3;
        hand->lighting.viewDetail[0] = 3;
        hand->lighting.unknown166 = 30;
        ++hand->phase;
        break;
    case 1:
        initModelAnimation(&hand->lighting, 63, 2);
        zeroVector(&hand->lighting.position);
        zeroVector(&hand->lighting.rotation);
        hand->flags |= HandLoaded;
        initBody(hand, &hand->lighting.position, &hand->lighting.rotation, 60, -200, 13004);
        hand->bodyType = 0;
        hand->shape = 2;
        hand->flags9a = 1;
        hand->damageFlags = 0x8f0020;
        hand->collisionFlags = 1;
        hand->damage = 0;
    }
}
