#include "actor_events.h"
#include "actor_movement.h"
#include "charm_shots.h"
#include "enemy_behavior.h"
#include "linkage.h"
#include "replay_effects.h"

void chooseBs06Chain(Actor *actor)
{
    int chance = 0;
    int roll;
    switch (actor->behaviorPhase) {
    case 0:
        actor->attack.hitPlayer = hitPlayerBody(actor);
        if (actor->attack.hitPlayer)
            ++actor->behaviorPhase;
    case 1:
        if (actor->lighting.frame < actor->attack.nextWindow->firstFrame)
            break;
        chance = actor->attack.hitPlayer ? 95 : 50;
        roll = randomBelow(100);
        if (roll > chance)
            actor->behaviorPhase = 100;
        else {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 2;
        }
        break;
    case 2:
        if (actor->phase > 2)
            actor->behaviorPhase = 100;
        break;
    case 100:
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}

void readBs06Guard(Actor *actor)
{
    if (!enemyMode) {
        actor->buttons = 0;
        if (randomBelow(100) < 80)
            actor->buttons = ButtonB;
    }
}

DATA_SECTION Vec4 bs06WarpPoints[3][8] = {
    { // Stage 6
        {3600, -4600, -950, 1}, {4140, -4600, -960, 1},
        {3890, -4600, -1320, 1}, {4300, -4600, -1860, 1},
        {3950, -4600, -2200, 1}, {4080, -4600, -2640, 1},
        {3600, -4600, -2980, 1}, {4180, -4600, -3000, 1}
    },
    { // Stage 4
        {11118, -3554, -6386, 1}, {11014, -3549, -6763, 1},
        {11110, -3549, -7327, 1}, {11608, -3549, -7210, 1},
        {12028, -3549, -7000, 1}, {12020, -3549, -6432, 1},
        {11458, -3552, -6306, 1}, {12001, -3549, -7468, 1}
    }
};

#define BS06_WARP
#define WARP_POINTS bs06WarpPoints
#include "fixed_warp.inl"
