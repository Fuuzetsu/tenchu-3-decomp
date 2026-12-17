#pragma once

#include "damage_contact.h"

enum HandFlags {
    HandCaught = 1, HandActive = 4, HandRegistered = 8,
    HandLoaded = 16, HandMotionEnded = 32
};

enum HandTrapFlags { TrapCooling = 1, TrapHolding = 2 };

struct HandTrap;
struct TrapHand : TrapContact {
    short unknown23c, index;
    HandTrap *trap;
    float reachTime, unknown248;
};

struct HandTrap : Task {
    TrapHand hands[3];
    short phase;
    unsigned short flags;
    float delay, cooldown;
    TrapHand *grip;
    float unknown714;
    short unknown718, nextAngle;
};

extern Vec4 handZones[2];
void registerHand(TrapHand *hand);
void unregisterHand(TrapHand *hand);
void animateHand(TrapHand *hand);
void withdrawHand(void *data);
void releaseGrip(void *data);
void joinGrip(void *data);
void reachForPlayer(void *data);
void loadHand(void *data);

signed char handAreaActive();
int triggerHandTrap(HandTrap *trap);
void releaseHandTrap(void *data);
void redrawHandTrap(void *data);
void waitForHandTrap(void *data);
void updateHandTrap(void *data);
HandTrap *startHandTrap();
