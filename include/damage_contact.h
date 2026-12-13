#pragma once

#include "stage.h"

enum ContactReaction { ActorAttack, NormalDamage, SpecialReaction, IgnoreContact };
enum ItemResistance { TakesItemDamage, ImmuneToItemDamage, RejectItem };

struct BlastContact : CollisionBody {
    unsigned char unknownA0[24];
    unsigned short flags;
    short phase, timer, bursts;
};

struct TrapContact : CollisionBody {
    ModelLighting lighting;
    short phase;
    unsigned short flags;
};

float adjustItemDamage(Actor *actor, float amount);
int launchesOnBlast(Actor *actor, float damage);
int itemResistance(Actor *actor);
int resistsBarrier(Actor *actor);
int checkSpecialContact(Actor *actor, CollisionBody *source);
